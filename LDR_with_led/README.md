# Light Sensor (LDR) with LED

- **Date:** 13 Dec 2026 (sketch last saved)
- **Board:** Arduino Uno R3 clone (assumed)
- **Status:** To confirm (working / needs a fix / retired)

## What it does
Measures how bright it is and blinks an LED when a strong light is close to the sensor.

## Components
- 1 LDR (light sensor)
- 1 LED (external, or the Uno's built-in one on pin 13: to confirm)
- To confirm: fixed resistor for the LDR and its value, or an LDR module instead

## Wiring
| Arduino pin | Connects to | Source |
|---|---|---|
| A0 | LDR signal | Code |
| 13 | LED | Code |
| 5V, GND | LDR circuit | To confirm |

Likely circuit if it is a bare LDR, because the reading goes **up** with light:

```
5V ----[ LDR ]----+----[ fixed resistor ]---- GND
                  |
                  A0
```

Breadboard notes: to confirm.

## Code
Sketch: [LDR_with_led.ino](LDR_with_led.ino). It prints each reading and blinks at 800 or above.

```cpp
  int brightness = analogRead(A0);
  Serial.println(brightness);
  if(brightness >= 800){
```

Readings noted in the sketch:

| Light | Reading |
|---|---|
| Natural light | about 630 |
| Bright light close to the LDR | 900 or more |

## Lessons learned
- Measure normal conditions first, then pick a threshold between "normal" and "bright". Here 800 sits between 630 and 900.

**Bugs fixed:** to fill in.

## Photo
None recorded.

## Possible next step
Turn it into a night light: LED on when the reading falls **below** a dark threshold.
