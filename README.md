# ESP32-C3 Fume Extractor

A soldering fume extractor with variable fan speed control built using the ESP32-C3 Super Mini microcontroller.

## Features

- Variable fan speed control via potentiometer
- PWM motor control through an IRLZ44N N-channel MOSFET
- LED indicators for fan status and speed band:
  - Blue LED: Fan ON/OFF
  - Green LED: Low speed (0–33%)
  - Yellow LED: Mid speed (34–66%)
  - Red LED: High speed (67–100%)
- Clean deadzone at the low end of the potentiometer to ensure the fan is fully off

## Hardware

| Component | Details |
|---|---|
| Microcontroller | ESP32-C3 Super Mini |
| Motor | 3–6V DC fan motor |
| MOSFET | IRLZ44N (logic-level N-channel) |
| Flyback diode | 1N4007 (across motor terminals) |
| Potentiometer | 10kΩ |
| LEDs | Blue, Green, Yellow, Red |

## Pin Mapping

| Pin | Function |
|---|---|
| GPIO0 | PWM output → MOSFET gate (via 100–220Ω resistor) |
| GPIO1 | Potentiometer wiper (ADC input) |
| GPIO5 | Blue LED (ON/OFF indicator) |
| GPIO6 | Red LED (High speed) |
| GPIO7 | Yellow LED (Mid speed) |
| GPIO8 | Green LED (Low speed) |

## Wiring

- Motor (+) → 5V pin
- Motor (–) → MOSFET Drain
- MOSFET Source → GND
- MOSFET Gate → GPIO0 (through 100–220Ω resistor; 10kΩ pull-down from gate to GND)
- Flyback diode: cathode (striped) → Motor (+), anode → Motor (–)
- Potentiometer: outer legs to 3.3V and GND, center wiper to GPIO1

## Files

- `fume_extractor.ino` — Arduino sketch for ESP32-C3 Super Mini

## Setup

1. Install the ESP32 board package in Arduino IDE (Espressif Systems).
2. Select **ESP32C3 Dev Module** as the board.
3. Upload `fume_extractor.ino`.
4. Turn the potentiometer to control fan speed.
