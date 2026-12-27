// ESP32 environmental monitor | Sivasahoo
// Based on the Sensor Interfacing Technique Report, Project 6.
// Demonstration only. See hardware/connections.md before wiring.
#include <Arduino.h>
#include <DHT.h>
#include <stdint.h>
#include <math.h>

// Demonstration settings. Keep each reset threshold below its trip threshold.
namespace settings {
constexpr float HOT_ON = 40.0f, HOT_OFF = 38.0f;
constexpr float WET_ON = 80.0f, WET_OFF = 75.0f;
constexpr uint32_t SAMPLE_MS = 2500, PIR_WARMUP_MS = 60000;
constexpr uint32_t DEBOUNCE_MS = 30, BEEP_MS = 150, PERIOD_MS = 2000;
constexpr uint8_t FAULT_AFTER = 3;
}

struct Monitor {
  bool hot = false, wet = false, fault = false, muted = false;
  bool pirReady = false, motion = false;
  uint32_t events = 0;
  uint8_t failures = 0;

  bool alarm() const { return hot || wet || fault; }
  bool led() const { return motion || alarm(); }

  // A failed read cannot clear an existing environmental alert.
  bool sample(float t, float rh, uint32_t now) {
    const bool valid = isfinite(t) && isfinite(rh) &&
                       t >= -40 && t <= 80 && rh >= 0 && rh <= 100;
    const bool wasHot = hot, wasWet = wet, wasFault = fault;
    if (valid) {
      failures = 0;
      fault = false;
      hot = hot ? t > settings::HOT_OFF : t >= settings::HOT_ON;
      wet = wet ? rh > settings::WET_OFF : rh >= settings::WET_ON;
    } else {
      if (failures < settings::FAULT_AFTER) ++failures;
      fault = failures >= settings::FAULT_AFTER;
    }
    if ((hot && !wasHot) || (wet && !wasWet) || (fault && !wasFault)) {
      muted = false;
      pulseStart = now;
    }
    if (!alarm()) muted = false;
    return valid;
  }

  // Arm only after observing an idle input following PIR stabilization.
  bool readMotion(bool high, uint32_t sinceBoot) {
    if (!pirReady) {
      if (sinceBoot >= settings::PIR_WARMUP_MS && !high) pirReady = true;
      return false;
    }
    const bool rising = high && !motion;
    if (rising) ++events;
    motion = high;
    return rising;
  }

  bool readMute(bool down, uint32_t now) {
    if (down != rawDown) {
      rawDown = down;
      edgeTime = now;
    }
    if (down != stableDown && now - edgeTime >= settings::DEBOUNCE_MS) {
      stableDown = down;
      if (down && alarm() && !muted) {
        muted = true;
        return true;
      }
    }
    return false;
  }

  bool buzzer(uint32_t now) {
    if (!alarm() || muted) return false;
    if (now - pulseStart >= settings::PERIOD_MS) pulseStart = now;
    return now - pulseStart < settings::BEEP_MS;
  }

 private:
  bool rawDown = false, stableDown = false;
  uint32_t edgeTime = 0, pulseStart = 0;
};


constexpr uint8_t DHT_PIN = 4, PIR_PIN = 27, LED_PIN = 2;
constexpr uint8_t BUZZER_PIN = 25, MUTE_PIN = 26;
DHT dht(DHT_PIN, DHT22);
Monitor monitor;
uint32_t bootTime, lastSample;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(PIR_PIN, INPUT);
  pinMode(MUTE_PIN, INPUT_PULLUP);
  dht.begin();
  bootTime = lastSample = millis();
  Serial.println("PIR warming up: allow 60 s, then wait for idle.");
}

void loop() {
  const uint32_t now = millis();
  if (monitor.readMotion(digitalRead(PIR_PIN) == HIGH, now - bootTime)) {
    Serial.printf("MOTION count=%lu\n", (unsigned long)monitor.events);
  }
  if (monitor.readMute(digitalRead(MUTE_PIN) == LOW, now)) {
    Serial.println("Buzzer muted for current alerts.");
  }

  if (now - lastSample >= settings::SAMPLE_MS) {
    lastSample = now;
    const float temp = dht.readTemperature();
    const float humidity = dht.readHumidity();
    if (monitor.sample(temp, humidity, now)) {
      Serial.printf("temp=%.1fC humidity=%.1f%% ", temp, humidity);
    } else {
      Serial.printf("DHT_ERROR consecutive=%u ", (unsigned)monitor.failures);
    }
    Serial.printf("pir=%s count=%lu hot=%d wet=%d fault=%d muted=%d led=%d\n",
                  !monitor.pirReady ? "WAIT" : (monitor.motion ? "HIGH" : "LOW"),
                  (unsigned long)monitor.events, monitor.hot, monitor.wet,
                  monitor.fault, monitor.muted, monitor.led());
  }

  digitalWrite(LED_PIN, monitor.led() ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, monitor.buzzer(now) ? HIGH : LOW);
  delay(2);  // Yield between input polls, independent of DHT sampling.
}
