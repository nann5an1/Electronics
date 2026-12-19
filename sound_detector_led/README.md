# Sound Detector with LED

- **Date:** 13 Dec 2026 (sketch last saved)
- **Board:** Arduino Uno R3 clone (assumed)
- **Status:** To confirm (working / needs a fix / retired)

## What it does
Listens for sound and flashes an LED when it gets louder than the quiet level.

## Components
- 1 sound sensor with an analog output (exact module to confirm)
- 1 LED (external, or the Uno's built-in one on pin 13: to confirm)

## Wiring
| Arduino pin | Connects to | Source |
|---|---|---|
| A0 | Sound sensor analog output | Code |
| 13 | LED | Code |
| 5V, GND | Sound sensor power | To confirm |

```
Sound sensor analog out ----> A0
Pin 13 ----> LED ----> GND   (add a resistor if external)
```

Breadboard notes: to confirm.

## Code
Sketch: [sound_detector_led.ino](sound_detector_led.ino). It checks how far each reading is from the quiet number, 410.

```cpp
  if (abs(soundLevel - 410) > 20) {        // 410 = your quiet number
```

## Lessons learned
- Sound swings above **and** below the quiet level, so `abs()` catches both directions.
- The quiet number comes from measuring. It may change with the room, or if the module is adjusted.

**Bugs fixed:** to fill in. A commented-out `pinMode(2, INPUT)` hints at an earlier version using pin 2.

## Photo
None recorded.

## Possible next step
Make it a clap switch: one clap turns the LED on, the next turns it off.
