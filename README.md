# Arduino Smart Irrigation

An educational Arduino-based plant monitoring and automatic watering prototype.

## Features
- Reads soil moisture and water level using analog inputs.
- Displays temperature, water level and moisture on a 16×2 I2C LCD.
- Activates a relay-controlled pump when the mapped soil moisture falls below 30%.
- Provides LED and buzzer alerts with potentiometer-controlled PWM levels.

## Architecture
```mermaid
flowchart LR
  S[Soil sensor] --> A[Arduino]
  W[Water level sensor] --> A
  T[DHT11] --> A
  P[Potentiometer] --> A
  A --> L[LCD]
  A --> R[Pump relay]
  A --> B[LED and buzzer]
```

## Pin assignments
| Component | Pin |
|---|---|
| DHT11 | D2 |
| Pump relay | D8 |
| Buzzer | D9 |
| LED | D10 |
| Potentiometer | A0 |
| Soil moisture | A1 |
| Water level | A2 |
| LCD | Board-specific I2C pins, address 0x27 |

## Setup (bench testing only)
1. Install Arduino IDE, DHT sensor library and a compatible LiquidCrystal_I2C library.
2. Open `firmware/SmartIrrigation/SmartIrrigation.ino`.
3. Select your actual Arduino board (the exact model was not specified in the source). Confirm pinout and LCD library compatibility.
4. Compile and test using a dummy load or indicator before connecting a pump. Verify relay polarity and use suitable power and protection circuitry.

## Status and limitations
Original sketch preserved; not compiled or hardware-tested for this portfolio. The code reads temperature but does not read humidity despite using a DHT11. Moisture and water-level percentages are uncalibrated ADC mappings, not validated measurements. Water level is displayed but does not inhibit the pump; dry-run protection and a maximum pump runtime are absent. Blocking delays slow sensor updates. The PWM buzzer control is not a calibrated volume control. Further work should add calibration, pump safeguards and nonblocking timing.

## Credits
Confirm ownership and publication permission before making the repository public. No license has been assigned in this starter.
