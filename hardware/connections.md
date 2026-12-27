# Hardware connections

Use a classic ESP32 DevKit with GPIO25, GPIO26 and GPIO27 exposed. The [wiring diagram](circuit-diagram.svg) groups pins by function. Follow the printed labels on your own board.

![Environmental monitor circuit](circuit-diagram.svg)

## Wiring table

Disconnect USB before rewiring. Use one USB power source. Connect the ground of every module to ESP32 GND. The 3.3 V and 5 V supplies are separate rails.

| Part | Connection | Detail |
|---|---|---|
| DHT22 pin 1 | 3V3 | Bare four-pin sensor, grille facing you and pins down, counted left to right |
| DHT22 pin 2 | GPIO4 | Connect a 10 kΩ pull-up from DATA to 3V3 unless already present on the breakout |
| DHT22 pin 3 | Leave open | No connection |
| DHT22 pin 4 | GND | For a three-pin module, follow its own labels instead |
| PIR VCC | USB 5 V rail on the board | Use a PIR rated for 5 V supply with a 3.3 V output. Check that your board exposes USB 5 V before connecting |
| PIR OUT | GPIO27 | Active HIGH. Do not connect a 5 V output directly to the ESP32 |
| PIR GND | GND | Check the module labels, as connector order can vary |
| Alert LED | GPIO2 → 330 Ω → anode | Cathode to GND. GPIO2 is a boot strap pin. Avoid external pull-ups on this line |
| Buzzer module VCC / GND | 3V3 / GND | Use a three-pin, active-HIGH 3.3 V active buzzer module with its own driver |
| Buzzer module SIG | GPIO25 | Connect a 10 kΩ pull-down between SIG and GND to hold it low during reset |
| Mute button | GPIO26 to GND | Normally open momentary switch. The sketch enables the internal pull-up. Use opposite contact groups on a four-leg button |

Use the board's 3V3 pin for the buzzer module supply. GPIO25 provides its control signal only. A bare buzzer, passive transducer or active-LOW module requires a different circuit or firmware. If you only have the original components, leave GPIO25 and GPIO26 unconnected.

## Troubleshooting

- **PIR stays in WAIT** — Allow a full minute, move away and wait for the module's output to return LOW. Check the delay adjustment and OUT pin.
- **DHT_ERROR** — Verify the data pin, 3.3 V supply, common ground and pull-up. Readings are taken every 2.5 seconds.
- **Buzzer stays on at idle** — Disconnect power and check the trigger polarity, ground and pull-down resistor.
- **Upload fails** — Check board and port selection. If needed, disconnect the external LED circuit from GPIO2 with power off before retrying.

## Component references

- [Espressif ESP32 GPIO capabilities and pin restrictions](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
- [Adafruit DHT22 power and pull-up connections](https://learn.adafruit.com/adafruit-io-basics-temperature-and-humidity/python-wiring)
- [Adafruit DHT22 sampling limits](https://learn.adafruit.com/dht/overview)
- [Adafruit PIR output and stabilization](https://learn.adafruit.com/pir-passive-infrared-proximity-motion-sensor/testing-a-pir)
