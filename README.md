# Arduino DHT11 I2C Weather Monitor

A compact, non-blocking weather monitor built around an AVR board, a **DHT11** sensor, and a **16x2 I2C LCD**. Rather than blocking `loop()` with `delay()` or wiping the screen on every glitch, the sketch polls on a `millis()` schedule, keeps the last valid reading during brief hiccups, and only raises a fault after consecutive failures.

## Overview
* Samples temperature and relative humidity every 2.5 seconds via the single-wire `DHT` library.
* Formats both rows to a fixed 16-character width so stale characters never linger on the HD44780 display.
* Keeps wiring minimal by routing display traffic over the two-wire I2C bus (`SDA` and `SCL`).
* Designed as a clean starting point for desk monitors, room loggers, or multi-sensor stations.

## Bill of Materials
* Arduino Uno or Nano (AVR-compatible board)
* DHT11 digital temperature and humidity sensor
* 16x2 character LCD with an I2C backpack
* Breadboard (optional)
* Jumper wires

## Wiring

### DHT11 Sensor
| Sensor Pin | Board Pin |
| :--- | :--- |
| `VCC` | `5V` |
| `GND` | `GND` |
| `DATA` | `D2` |

### 16x2 I2C LCD
| Module Pin | Arduino Uno / Nano |
| :--- | :--- |
| `VCC` | `5V` |
| `GND` | `GND` |
| `SDA` | `A4` |
| `SCL` | `A5` |

## Setup & Notes
* **I2C Address:** Most backpacks default to `0x27`, while some revisions use `0x3F`. Run an I2C scanner sketch if the backlight turns on without text.
* **Required Libraries (Arduino IDE):**
  * `DHT sensor library` (Adafruit)
  * `Adafruit Unified Sensor`
  * `LiquidCrystal_I2C`
