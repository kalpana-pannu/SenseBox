# SenseBox Phase 1: Project Documentation

## 1. Problem

Indoor air quality changes slowly and people notice only when the room feels stuffy or smells. Most low-cost monitors only display numbers, so someone has to read them and react.

## 2. Goal

Build a low-cost ESP32 node that measures air-quality trend, temperature and humidity, decides whether the air is good, warning or bad, signals the result locally, and logs every sample so the behaviour can be checked.

## 3. Hardware

| Part | Purpose | Pin |
|---|---|---|
| ESP32 Dev Module | Controller | - |
| MQ135 | Air-quality trend (AOUT) | GPIO34 via 10k / 10k divider, sensor at 5V |
| DHT22 | Temperature and humidity | GPIO4 |
| OLED SSD1306 (I2C) | Live status | SDA GPIO21, SCL GPIO22 |
| 3-pin buzzer module | Alert on BAD AIR | GPIO18 |
| Green / yellow / red LED | Status (220 ohm each) | GPIO25 / 26 / 27 |

Wiring photo: `wiring.jpg` (add to this folder)

### Circuit notes

- The MQ135 can output up to its supply voltage. A two-resistor voltage divider keeps the signal at the ESP32 pin within 3.3V.
- Analog sensors use ADC1 pins (GPIO32-39), which keep working when Wi-Fi is used later.
- All grounds are shared.

## 4. Method

1. **Calibration:** 30 s of clean-air readings are averaged into a baseline.
2. **Sampling:** every 2 s the MQ135 is read (average of 10 samples) and `delta = reading - baseline`.
3. **State machine with hysteresis:** GOOD -> WARNING -> BAD AIR, with lower thresholds for going back down, so the state does not flicker.
4. **Outputs:** OLED screens (air status, climate), LEDs, buzzer in BAD AIR, and a CSV line over serial.

CSV columns: `ms, temp_C, humidity, mq_raw, mq_delta, state`

Thresholds used (change above clean-air baseline): YELLOW_ON 15, YELLOW_OFF 6, RED_ON 30, RED_OFF 20

## 5. Tests and results

| Test | Result |
|---|---|
| Stability / false-alarm test | 3.2 hours, 2,774 samples, 0 false alarms, 0 resets |
| Clean-air variation | MQ135 raw 170-181, temperature 22.3-22.9 C, humidity 61-63% |
| Alcohol stimulus | Delta about +33, recovery in about 15-20 s |
| Perfume stimulus | State reached BAD AIR (delta at least +116), then recovered through WARNING |
| Peak delta (perfume) | [fill in] |
| Response time | [fill in] s |
| Recovery time | about 60 s for red to clear, longer for green |

Log file: `data/SenseBox_False_Alarm_Test.csv`

## 6. Problems met and how they were solved

| Problem | Fix |
|---|---|
| MQ135 output could exceed the ESP32 pin limit | Added a 10k / 10k voltage divider |
| Readings jumped or stuck at one value | Reseated loose wires, checked the divider junction |
| Thresholds never triggered | Replaced guessed values with ones based on logged data |
| Alert flickered near a threshold | Added hysteresis |
| Upload failures | Held BOOT, changed upload settings, checked the cable |
| Sensor drifted after power-on | Let it warm up, then calibrated the baseline |

## 7. Limitations

- The MQ135 is a rough, non-selective sensor. Values are a trend, not calibrated concentrations.
- It responds poorly to smoke particles. A PM2.5 sensor is planned.
- The longest false-alarm test was 3.2 hours.
- Thresholds were tuned by hand for one room.
- The serial capture recorded about one line every 4 s while the sketch samples every 2 s, so some lines were dropped by the capture.

## 8. Next steps

- Add a PM2.5 sensor, an RTC and SD logging.
- Add an actuator (vent or fan) and verify the effect on the readings.
- Send data over MQTT to a live dashboard.
- Compare a simple threshold detector with an ML detector, and report both honestly.
