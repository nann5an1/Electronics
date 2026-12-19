# Potentiometer Tester

- **Date:** 10 Dec 2026 (sketch last saved)
- **Board:** Arduino Uno R3 clone (assumed)
- **Status:** To confirm (working / needs a fix / retired)

## What it does
Turning a knob changes an LED's brightness, and a buzzer sounds when the level gets high.

## Components
- 1 potentiometer
- 1 LED
- 1 passive buzzer
- To confirm: LED resistor and its value

## Wiring
| Arduino pin | Connects to | Source |
|---|---|---|
| A0 | Potentiometer middle leg | Code (pin); standard wiring (leg) |
| 5V, GND | Potentiometer outer legs | Standard wiring, to confirm |
| 9 (PWM) | LED | Code |
| 8 | Buzzer + leg | Code comment |
| GND | Buzzer - leg | Code comment |

```
5V ----[ potentiometer ]---- GND
             |
             A0
Pin 9 ----[ resistor ]----(LED)---- GND
Pin 8 ----(+ buzzer -)---- GND
```

Breadboard notes: to confirm.

## Code
Sketch: [potentiometer_tester.ino](potentiometer_tester.ino). It scales the knob reading to LED brightness and beeps from level 150 upwards.

```cpp
  int potValue = analogRead(potPin);              // 0–1023
  int level = map(potValue, 0, 1023, 0, 255);     // 0–255
  analogWrite(ledPin, level);
```

## Lessons learned
- `analogRead` gives 0-1023 but `analogWrite` takes 0-255, so `map()` converts between them.
- Dimming needs a PWM pin, such as pin 9.
- A passive buzzer needs `tone()` to make a pitch.

**Bugs fixed:** to fill in.

**Small mismatch:** the comment says 440 Hz, but the code plays 300 Hz.

## Photo
None recorded.

## Possible next step
Make the knob change the buzzer's pitch as well.
