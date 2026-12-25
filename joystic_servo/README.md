# Joystick Servo

- **Date:** 25 Dec 2026
- **Board:** Arduino Uno R3 clone
- **Status:** Working

## What it does
The joystick's left/right axis (VRX) turns an SG90 servo smoothly, and pushing the stick in a direction lights one of four LEDs.

## Components
- Joystick module (GND, 5V, VRX, VRY, SW)
- SG90 micro servo
- 4 LEDs with a resistor each (330 Ω suggested)
- Breadboard and jumper wires

## Wiring
| Arduino pin | Connects to |
|---|---|
| A0 | Joystick VRX (left/right) |
| A1 | Joystick VRY (up/down) |
| 4 | Joystick SW (button; left unused in the final code) |
| 9 | Servo signal (orange wire) |
| 5V | Joystick 5V, servo power (red) |
| GND | Joystick GND, servo ground (brown), LED short legs |
| 7 | LEFT LED, through a resistor |
| 2 | UP LED, through a resistor |
| 12 | RIGHT LED, through a resistor |
| 13 | DOWN LED, through a resistor |

## Code
Sketch: [joystic_servo.ino](joystic_servo.ino). Read X on A0 and Y on A1. Pushing X past a dead zone of ±60 around 512 nudges the servo angle each loop, so the servo keeps turning while the stick is held. The angle is kept between 0 and 180. Each LED lights when its axis crosses a threshold (300 low, 650 high).

```cpp
if (abs(x - 512) > 60) {
  angle += map(x, 0, 1023, -3, 3);
}
angle = constrain(angle, 0, 180);
servo.write(angle);
```

## Lessons and bugs fixed
- VRX and VRY are analog (0 to 1023, about 512 at the centre). SW is digital and reads LOW when pressed, with `INPUT_PULLUP`.
- `map()` rescales one range into another. The SG90 covers about 180°, not 90°.
- A dead zone is needed because a joystick never rests at exactly 512.
- Toggling an LED inside `loop()` flips it every pass, so it flickers. Setting the LED to match the condition (`digitalWrite(LED, y > HIGH_T)`) keeps it steady while the stick is held.
- The real range of an axis isn't always full. Print it in the Serial Monitor and set the thresholds from what it shows. The DOWN LED needed this check.
- The axes leak a little into each other, because a thumb never pushes exactly straight.
- A typo (`RIGHT_LEDD`) stopped it compiling.

## Photo
None logged yet. Layout sketch: not drawn yet.

## Possible next step
Use the same stick to drive the 28BYJ-48 stepper, or use VRY for a second servo to make a pan and tilt mount.
