# SenseBox

A low-cost, closed-loop indoor air-quality system built on an ESP32: **sense -> decide -> act -> verify**.

Most air monitors only display numbers. SenseBox is being built to detect a problem, act on it automatically (fan, vent, later a robot), and then check that the air actually improved.

Built in public, one phase at a time, by a 2nd-year engineering student.

## Roadmap

| Phase | What it does | Status |
|---|---|---|
| 1 | Air Alert Station: MQ135, DHT22, OLED, LEDs, buzzer, CSV logging | Done |
| 2 | Auto-vent controller: reacts to air and rain, then verifies the result | In progress |
| 3 | Comfort and mold-risk advisor (heat index, dew point) | Planned |
| 4 | Noise and vibration event monitor | Planned |
| 5 | MQTT telemetry and live dashboard | Planned |
| 6 | Anomaly detection: simple threshold vs. ML, compared honestly | Planned |
| 7 | Rover integration with ROS 2 | Planned |

## Phase 1: Air Alert Station

An ESP32 reads a gas sensor (air-quality trend), temperature and humidity. It calibrates a clean-air baseline, classifies the air as GOOD / WARNING / BAD AIR using a hysteresis state machine, and shows the result on an OLED, three LEDs and a buzzer. Every sample is logged as CSV.

| Test | Result |
|---|---|
| Stability / false-alarm test | 3.2 hours, 2,774 samples, 0 false alarms, 0 resets |
| Alcohol stimulus | Delta rose about +33, recovered in about 15-20 s |
| Perfume stimulus | Delta of at least +116, state reached BAD AIR, then recovered through WARNING |

Full details, wiring and code: [phase1-air-alert](phase1-air-alert/README.md)

## Repository layout

```
sensebox/
|-- README.md
|-- LICENSE
|-- phase1-air-alert/
|   |-- README.md
|   |-- firmware/
|   |-- data/
|   `-- docs/
`-- (later phases are added as folders)
```

## Limitations

- The MQ135 is a rough, non-selective gas sensor. Readings are an air-quality **trend**, not calibrated gas concentrations.
- Thresholds are tuned by hand for one room.
- The current false-alarm test is short (3.2 hours). A longer run is planned.
- Smoke detection needs a particle (PM2.5) sensor, which is on the roadmap.

## How this project is built

- Wiring, debugging, testing, threshold tuning and data collection: done by me.
- Firmware: developed with AI assistance, and I can explain every part of it.
- Every result in this repository comes from logged data, which is included.

## Author

kalpana pannu ,Tech 2nd year CSE-AIML

## License

MIT. See [LICENSE](LICENSE).
