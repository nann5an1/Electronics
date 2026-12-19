# Motion-Sensing Fan with OLED

- **Date:** 17 Dec 2026 (sketch last saved)
- **Board:** Arduino Uno R3 clone (assumed)
- **Status:** To confirm (working / needs a fix / retired)

## What it does
Turns a fan on when the sensor sees movement, and shows "MOTION!" or "quiet" on a small screen.

## Components
- 1 PIR motion sensor
- 1 SSD1306 OLED screen, 128x64, I2C
- 1 fan
- To confirm: the fan's driver (relay or transistor) and its power supply

## Wiring
| Arduino pin | Connects to | Source |
|---|---|---|
| 2 | PIR output | Code |
| 13 | Fan control signal | Code |
| A4 (SDA) | OLED SDA | Uno's standard I2C pin |
| A5 (SCL) | OLED SCL | Uno's standard I2C pin |
| 5V, GND | PIR and OLED power | To confirm |

```
PIR OUT  ----> Pin 2
Pin 13   ----> [ relay / transistor: to confirm ] ----> Fan
A4 (SDA) <---> OLED SDA   (address 0x3C)
A5 (SCL) ----> OLED SCL
```

> **Safety:** a fan motor should not be powered straight from an Arduino pin. It needs a relay or transistor in between, and a bare transistor also needs a flyback diode across the motor.

Breadboard notes: to confirm.

## Code
Sketch: [motion_sensored_fan.ino](motion_sensored_fan.ino). It redraws the screen only when the motion state changes.

Libraries: Adafruit SSD1306, Adafruit GFX, Adafruit BusIO.

```cpp
  if (motion != lastMotion) {        // EDIT 2: only redraw when it changed
    oled.clearDisplay();
    oled.setCursor(0, 0);
    oled.println(motion ? "MOTION!" : "quiet");
    oled.display();
    lastMotion = motion;             // EDIT 3: remember the new state
    }
```

## Lessons learned
- Redraw a screen only when something changes.
- `Wire.setWireTimeout(3000, true)` makes I2C give up after 3 ms instead of waiting forever.
- A short `delay(50)` slows down the flood of Serial messages.

**Bugs fixed:** the comments suggest a screen/I2C freeze and a Serial flood were tackled. Exact symptoms: to confirm.

## Photo
None recorded.

## Possible next step
Keep the fan running for a few seconds after motion stops, using `millis()`.
