# OPT_SPT

Arduino ESP32 robot project for line-following and cube-dropping missions.

## Overview

OPT_SPT is an ESP32-based autonomous robot that follows a line using 4 sensors, navigates with PD/Yaw control, and drops cubes via servo-actuated left/right droppers. Missions (`Box1`–`Box4`) pick up cans and place them on numbered stands; `EndMission` drives to the finish point.

## Hardware

- ESP32 (PTBOT AtomVX platform)
- 4 line-following sensors (S0–S3)
- 2 servos (cube dropper left/right)
- Switches A and B (mode selection / calibration / start)
- LCD display
- Encoders (ESP32Encoder)
- I2C (SoftI2C)

## Libraries

- `PTBOTAtomVX`
- `ESP32Encoder`
- `SoftI2C`

Install via Arduino Library Manager before compiling.

## Pinout

```
Servo pins:  {6, 5, 4, 0, 1, 2, 3}
Line sensor min (black): {90, 90, 100, 160}
Line sensor max (white): {570, 560, 680, 930}
```

## Files

| File | Purpose |
|------|---------|
| `OPT_SPT.ino` | Main sketch; `setup()` and `loop()` |
| `Func_Move.ino` | Movement functions (`FF` forward with PD control, ramp up/down) |
| `Func_Spint-Turn.ino` | Spin and turn functions |
| `Sensor.ino` | Line sensor reading, threshold, assembly mode, STOP |
| `BoxDrop.ino` | Cube dropper servos, mutex, FreeRTOS `DropBoxLoop` |
| `Box1.ino`–`Box4.ino` | Individual box missions |
| `EndMission.ino` | End-of-mission routine |
| `_Examples.ino` | Example routines |

## Usage

1. Open `OPT_SPT.ino` in the Arduino IDE.
2. Select your ESP32 board and upload.
3. In `loop()`, uncomment the mission you want to run:
   ```cpp
   Box1();  // pick up can and place on stand 1
   // Box2();
   // Box3();
   // Box4();
   // EndMission();
   ```
4. Press switches A + B to enter assembly/calibration mode.

## Modes

- `RUN` / `RUN_IN_BACKGROUND` — run movement immediately
- `WAIT` / `WAIT_UNTIL_DONE` — wait until movement completes
- `NO_SWITCH_LR` / `SWITCH_LR` / `SWITCH_RL` — switch direction modes

## License

MIT
