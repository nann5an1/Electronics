# Button Memory

- **Date:** 5 Dec 2026 (sketch last saved)
- **Board:** Arduino Uno R3 clone (assumed)
- **Status:** To confirm (working / needs a fix / retired)

## What it does
Counts your button clicks, waits for 2 seconds of silence, then blinks the LED the same number of times.

## Components
- 1 push button
- 1 LED (external, or the Uno's built-in one on pin 13: to confirm)
- To confirm: LED resistor, if the LED is external

## Wiring
| Arduino pin | Connects to | Source |
|---|---|---|
| 2 | Button, one side | Code |
| GND | Button, other side | Implied by `INPUT_PULLUP` |
| 13 | LED | Code |

```
Pin 2  ----[ button ]---- GND
Pin 13 ----[ resistor ]----(LED)---- GND   (if external)
```

Breadboard notes: to confirm.

## Code
Sketch: [btn_memory.ino](btn_memory.ino). It compares this round's button state with the last one, so holding the button counts only once.

```cpp
  if (pressed && !lastPressed) {     // a NEW click only
    count++;
    lastClickedTime = millis();      // remember when
  }
```

## Lessons learned
- `INPUT_PULLUP` makes a pressed button read `LOW`.
- Remembering the previous state turns a long press into one click.
- `delay(20)` ignores button shake (bounce).
- `millis()` can measure how long it has been since the last click.

**Bugs fixed:** to fill in.

**Known limit:** clicks made while the LED is blinking are missed, because `delay()` pauses everything.

## Photo
None recorded.

## Possible next step
Replace the blinking `delay()` calls with `millis()` so it can still hear clicks during playback.
