# Reflex Tester

- **Date:** 6 Dec 2026 (sketch last saved)
- **Board:** Arduino Uno R3 clone (assumed)
- **Status:** Game logic written; score display unfinished. Whether it works on the board: to confirm

## What it does
Lights a random LED and gives you 1.5 seconds to press the matching button, for 10 rounds.

| What happens | Score |
|---|---|
| Correct button | +1 |
| Wrong button | -1 |
| Too slow | No change |

## Components
- 3 push buttons (yellow, green, red)
- 3 LEDs (yellow, green, red)
- To confirm: 3 LED resistors and their value

## Wiring
| Colour | LED pin | Button pin |
|---|---|---|
| Yellow | 8 | 2 |
| Green | 12 | 4 |
| Red | 13 | 7 |

The other side of each button goes to GND (implied by `INPUT_PULLUP`). Leave A5 unconnected: its electrical noise seeds the random numbers.

```
Pin 8 / 12 / 13 ----[ resistor ]----(LED)---- GND
Pin 2 / 4 / 7   ----[ button ]--------------- GND
```

Breadboard notes: to confirm.

## Code
Sketch: [reflex_tester.ino](reflex_tester.ino). Each LED is paired with its button, and a helper checks whether the press matches.

```cpp
bool colorPairCheck(int ledPin, int btnPin){
  for(int i = 0; i < 3; i++){
    if(PAIRS[i].ledPin == ledPin && PAIRS[i].btnPin == btnPin)
      return true;
  }
  return false;
}
```

## Lessons learned
- A `struct` keeps things that belong together, like an LED and its button.
- `millis()` gives the player a time window while still checking buttons.
- Waiting for the finger to lift stops one long press being read twice.

**Bugs fixed:** to fill in.

**Still open in the code:**
- `display()` is empty, and `digitDisplay` is calculated but never shown.
- The comments in `PAIRS` swap Red and Green. The pins are right, so the game is unaffected.
- A button already held when the LED lights counts as an answer.
- Playing again needs the reset button.

## Photo
None recorded.

## Possible next step
Finish `display()` so the score appears on a 7-segment digit.

## Related
[potentiometer_tester](potentiometer_tester/README.md) is a separate sketch stored in this folder.
