# ESP32 environmental monitor

An ESP32 reads temperature and humidity from a DHT22 and counts motion events from a PIR sensor. The LED shows motion or an active alert. A short buzzer pulse signals high temperature, high humidity or repeated sensor failures. Press the button to silence the current alert.

**[Open the upgraded Arduino sketch](EnvironmentMonitor/EnvironmentMonitor.ino)** · [Pin connections](hardware/connections.md)

![ESP32 connections for the DHT22, PIR sensor, LED, active buzzer module and mute button](hardware/circuit-diagram.svg)

## Components Required

| Quantity | Component | Purpose |
| --- | --- | --- |
| 1 | Classic ESP32 DevKit | Controller |
| 1 | DHT22 | Temperature and humidity |
| 1 | PIR module (5 V supply, 3.3 V output) | Motion sensing |
| 1 | LED | Alert |
| 1 | 330 Ω resistor | LED current limit |
| 1 | 10 kΩ resistor (if not on DHT22 breakout) | DHT22 data pull-up |
| 1 each, optional | 3.3 V active-HIGH buzzer module with driver; normally-open pushbutton; 10 kΩ resistor | Audio alert, mute and buzzer pull-down |
| 1 | USB cable / suitable USB power supply | Board power and programming |
| As needed | Breadboard and jumper wires | Low-voltage bench connections |

## Build and run

1. Use a classic ESP32 DevKit, DHT22, PIR sensor with 3.3 V logic, LED and 330 Ω resistor. For sound and mute control, add a 3.3 V active buzzer module with an onboard driver and a normally open pushbutton. See the [wiring guide](hardware/connections.md) for the two 10 kΩ resistors and power connections.
2. Download or clone the whole repository. In Arduino IDE, install **esp32 by Espressif Systems** in Boards Manager. In Library Manager install **DHT sensor library by Adafruit** and **Adafruit Unified Sensor**.
3. Open `EnvironmentMonitor/EnvironmentMonitor.ino`. Select the matching board and serial port, then upload.
4. Open Serial Monitor at **115200 baud**. The first DHT reading arrives after 2.5 seconds. The PIR shows `WAIT` for at least 60 seconds and arms once it reads LOW. Stand clear until it shows `LOW`.
5. Walk across the sensor's field of view. Each LOW-to-HIGH transition adds one event. A sustained HIGH counts only once. The counter resets on restart.

## Alert behavior

| Condition | Activates | Clears | Response |
|---|---|---|---|
| Motion | Armed PIR goes HIGH | PIR goes LOW | LED and event count only |
| Temperature | At or above 40 °C | At or below 38 °C | LED and buzzer |
| Humidity | At or above 80% RH | At or below 75% RH | LED and buzzer |
| DHT22 fault | Three consecutive invalid samples | Next valid sample | LED and buzzer |

The separate on and off thresholds prevent rapid switching near the limit. Invalid samples leave existing temperature and humidity alerts active. The LED stays on until **all** active conditions clear.

The buzzer pulses for 150 ms every 2 seconds. Press **Mute** once to stop the sound. The LED and Serial Monitor keep reporting the condition. A new cause reactivates the buzzer, even if the button is still held. Release and press again to mute it.

### Example serial output

```text
MOTION count=1
temp=25.0C humidity=84.0% pir=LOW count=1 hot=0 wet=1 fault=0 muted=0 led=1
Buzzer muted for current alerts.
```

## Test without heating the sensor

- For a bench test, temporarily set `HOT_ON` just below the measured room temperature and `HOT_OFF` two degrees lower under `namespace settings` in the sketch. Upload, check the LED and buzzer, and press Mute. Restore the original settings and upload again.
- To simulate a missing DHT22, disconnect power, remove the data jumper and restart. Check for `fault=1` after three failed reads. Power down before reconnecting it.

## Project scope

The monitor works without the optional sound circuit. There is no network connection or permanent event storage.

This classroom prototype measures temperature, humidity and PIR activity. It cannot detect smoke, identify wildlife or determine air quality. The thresholds are demonstration values. Do not use it as a fire alarm or for safety-critical decisions.

**Author** Sivasahoo · [Original mini project](https://github.com/sivashaoo/mini-projects/tree/main/environment-monitoring)
