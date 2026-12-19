# Water Level Sensor

- **Date:** 13 Dec 2026 (sketch last saved)
- **Board:** Arduino Uno R3 clone (assumed)
- **Status:** To confirm (working / needs a fix / retired)

## What it does
Reads a water sensor and lights more outputs as the level rises, like a simple gauge.

## Components
- 1 analog water level sensor
- 3 LEDs (the code has three on/off outputs; LEDs and colours to confirm)
- To confirm: 3 LED resistors and their value

## Wiring
| Arduino pin | Connects to | Turns on when reading is |
|---|---|---|
| A0 | Water sensor signal | - |
| 2 | LED 1 | Above 300 |
| 4 | LED 2 | Above 500 |
| 7 | LED 3 | Above 700 |

Sensor power and GND: to confirm.

```
Water sensor signal ----> A0
Pin 2 / 4 / 7 ----[ resistor ]----(LED)---- GND
```

Breadboard notes: to confirm.

## Code
Sketch: [water_sensor.ino](water_sensor.ino). Each output has its own threshold.

```cpp
  digitalWrite(2, level > 300 ? HIGH : LOW);
  digitalWrite(4, level > 500 ? HIGH : LOW);
  digitalWrite(7, level > 700 ? HIGH : LOW);
```

## Lessons learned
- Analog pins read by default, so A0 needs no `pinMode`.
- Several thresholds turn one sensor into a level gauge.

**Bugs fixed:** to fill in.

**Tidy-up:** the three "turn all off first" lines aren't needed, because the next lines already set every LED on or off.

## Photo
None recorded.

## Possible next step
Add a buzzer alarm for the highest level.
