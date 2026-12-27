# Tilt Plank

- **Date:** 27 Dec 2026
- **Board:** Arduino Uno R3 clone
- **Status:** Working

## What it does
Tilting the MPU6050 tilts a plank in a window on the computer, and a ball rolls along it.

## Components
- MPU6050 accelerometer and gyro module (I2C)
- USB cable to the computer
- Breadboard and jumper wires

## Wiring
| Arduino pin | Connects to |
|---|---|
| A4 | MPU6050 SDA |
| A5 | MPU6050 SCL |
| 5V | MPU6050 VCC (to confirm: 5V or 3.3V) |
| GND | MPU6050 GND |

On the Uno, A4 and A5 are the I2C pins, so `mpu.begin()` uses them without setting any pins in code.

## Code
Two parts that talk over USB serial at 115200 baud:

- [gyro_MPU6050.ino](gyro_MPU6050.ino) runs on the Arduino. It reads the sensor with the Adafruit MPU6050 library and prints the X, Y and Z acceleration as one line: `x,y,z`.
- [plank_til.py](plank_til.py) runs on the computer. It reads the newest line from COM7, turns X and Z into a tilt angle with `atan2`, and draws the plank and ball with pygame.

```cpp
Serial.print(accelerator.acceleration.x);
Serial.print(",");
Serial.print(accelerator.acceleration.y);
Serial.print(",");
Serial.println(accelerator.acceleration.z);
```

```python
ax, ay, az = map(float, parts)
angle = SIGN * math.degrees(math.atan2(ax, az))
```

### Running the Python side
1. Install Python 3 (tick "Add python.exe to PATH").
2. `python -m pip install pygame pyserial` (the package is `pyserial`, even though the code says `import serial`).
3. Set `PORT` in `plank_til.py` to the Arduino's port (Arduino IDE: Tools → Port).
4. `python plank_til.py`

## Lessons learned and bugs fixed
- **The serial format must match exactly.** The sketch first printed labelled text ("Acceleration X: … m/s^2", plus gyro and temperature lines). The Python script expects only three numbers with commas, so it could not read anything and the plank never moved. The fix was printing just `x,y,z`.
- **Only one program can use a COM port at a time.** "PermissionError: Access is denied" on COM7 meant the Arduino Serial Monitor still had the port open. Close the Serial Monitor and Serial Plotter before starting the script, and stop the script before uploading a new sketch.
- **Tilt from gravity:** when the sensor is still, the accelerometer measures gravity. `atan2(x, z)` gives the angle gravity has swung away from straight down, which is the tilt along one axis.
- If the plank tilts the wrong way, flip `SIGN` between `-1` and `1`.

## Photo
None logged yet. Layout sketch: not drawn yet.

## Possible next step
Lower `delay(500)` to about `delay(20)` so the plank follows the sensor smoothly, then use the Y axis too and make it a 2D tilt maze.
