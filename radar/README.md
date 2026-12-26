# Radar

- **Date:** 26 Dec 2026
- **Board:** Arduino Uno R3 clone
- **Status:** Working

## What it does
A 28BYJ-48 stepper swings a quarter turn forward and back, then the HC-SR04 ultrasonic sensor measures the distance, and a buzzer sounds if something is 15 cm away or closer.

## Components
- 28BYJ-48 stepper motor
- ULN2003 driver board (the green board with pins IN1 to IN4)
- HC-SR04 ultrasonic sensor
- Passive buzzer (driven with `tone()`)
- Breadboard and jumper wires

## Wiring
| Arduino pin | Connects to |
|---|---|
| 9 | ULN2003 IN1 |
| 10 | ULN2003 IN2 |
| 11 | ULN2003 IN3 |
| 8 | ULN2003 IN4 |
| 5 | HC-SR04 TRIG |
| 6 | HC-SR04 ECHO |
| 13 | Buzzer + |
| 5V | HC-SR04 VCC, ULN2003 + (to confirm) |
| GND | HC-SR04 GND, ULN2003 −, buzzer − |

The motor plugs into the white 5-pin socket on the ULN2003. Pin numbers are worked out from the sketch.

## Code
Sketch: [radar.ino](radar.ino). Each loop turns the stepper 512 steps forward and 512 back at 10 RPM. It then sends a 10 µs pulse on TRIG, times the echo with `pulseIn()`, turns it into centimetres and prints it. If the reading is between 1 and 15 cm it prints "hit" and plays a 1000 Hz tone.

```cpp
Stepper motor(STEPS, 9, 11, 10, 8); // IN1, IN3, IN2, IN4

long time = pulseIn(ECHO, HIGH, 30000);
int cm = time * 0.034 / 2;
if (cm > 0 && cm <= 15) {
  tone(BUZZER, 1000);
}
```

## Lessons learned

**28BYJ-48 stepper**
- It moves in small fixed steps instead of spinning freely. With the `Stepper` library, 2048 steps make one full turn, so 512 steps is a quarter turn (90°).
- `step()` with a negative number turns it backwards.
- `setSpeed()` is in RPM. It is a slow, geared motor, so keep the speed low (about 10 to 15 RPM). Too fast and it hums without turning.
- `step()` blocks: nothing else in the sketch runs until the move is finished.

**ULN2003 driver (green board, IN1 to IN4)**
- The Arduino pins can't give enough current to drive the motor coils directly. The ULN2003 is the go-between: the Arduino sends small signals to IN1 to IN4 and the board switches the bigger current to the motor.
- Its four LEDs show which coil is on, which helps when checking the wiring.
- The pin order in `Stepper()` must be IN1, IN3, IN2, IN4. IN1 and IN3 are a pair and IN2 and IN4 are a pair. Here that is pins 9 and 11, then 10 and 8, so the call is `Stepper(2048, 9, 11, 10, 8)`. In the plain order the motor only shakes.

**HC-SR04 ultrasonic sensor**
- TRIG sends a sound pulse: hold it LOW for 2 µs, HIGH for 10 µs, then LOW again.
- ECHO stays HIGH for as long as the sound takes to go out and come back. `pulseIn(ECHO, HIGH)` measures that time in microseconds.
- Distance in cm = time × 0.034 ÷ 2. Sound travels about 0.034 cm per µs, and the time is divided by 2 because it covers the trip there and back.
- The third argument of `pulseIn()` (30000 µs) is a timeout. With no echo it returns 0, so the code checks `cm > 0` to skip readings with nothing in range.

## Photo
None logged yet. Layout sketch: not drawn yet.

## Possible next step
Measure at several points along the swing (for example every 64 steps) so it works like a real sweeping radar, and show the distances on the OLED.
