# Wiring: SenseBox Phase 1 (Air Alert Station)

Photo of the build: `wiring.jpg`
Schematic: `schematic.png`

## Pin table

| Part | Part pin | ESP32 pin | Notes |
|---|---|---|---|
| OLED SSD1306 (I2C, 0x3C) | VCC | 3V3 | |
| | GND | GND | |
| | SDA | GPIO21 | |
| | SCL | GPIO22 | |
| DHT22 | VCC | 3V3 | |
| | DATA | GPIO4 |  3-pin module: no resistor needed |
| | GND | GND | |
| MQ135 module | VCC | 5V (VIN) | Heater needs 5V |
| | GND | GND | |
| | AOUT | GPIO34 | Through the voltage divider below |
| | DOUT | not connected | |
| Buzzer (3-pin module) | VCC | 3V3 | |
| | GND | GND | |
| | I/O | GPIO18 | Active-LOW module |
| Green LED | anode | GPIO25 | Through 220 ohm |
| Yellow LED | anode | GPIO26 | Through 220 ohm |
| Red LED | anode | GPIO27 | Through 220 ohm |
| All LEDs | cathode | GND | |

## MQ135 voltage divider

```
MQ135 AOUT --- 10k ---+--- GPIO34
                      |
                     10k
                      |
                     GND
```

The sensor runs at 5V and its output can rise above 3.3V. The divider halves the signal so the ESP32 pin stays within range. GPIO34 is an ADC1 pin, so it keeps working if Wi-Fi is used later.

## Power and ground

- 3V3: OLED, DHT22, buzzer module
- 5V (VIN, from USB): MQ135 only
- All grounds are joined to one ESP32 GND

## Components

| Qty | Part |
|---|---|
| 1 | ESP32 Dev Module |
| 1 | MQ135 gas sensor module |
| 1 | DHT22 |
| 1 | 0.96" OLED (I2C) |
| 1 | 3-pin buzzer module |
| 3 | LEDs (green, yellow, red) |
| 3 | 220 ohm resistors |
| 2 | 10k resistors (MQ135 divider) |
| 1 | 10k resistor (DHT22 pull-up, 4-pin sensor only) [DELETE IF 3-PIN] |
| 1 | Breadboard and jumper wires |

## Notes

- Analog sensors use ADC1 pins (GPIO32-39).
- Avoid GPIO0, 2, 12, 15 for outputs that could affect boot or upload.
- The light and rain sensors from the early prototype are not used in the Phase 1 code.
