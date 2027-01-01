English | [日本語](README.ja.md) · [← Top page](../README.md)

# Software (Software guide)

Examples for the Teensy 4.0 on the palm board and for the PC. Try them from the top.

| | Folder | What it does | Servos | Viewer |
|---|---|---|---|---|
| [Example 1](#example-1-tactile-sensors-as-text) | [`sample1_paxini_test/`](sample1_paxini_test/) | Show the tactile sensor values as text | none | — |
| [Example 2](#example-2-tactile-sensors-in-the-viewer) | `sample1_paxini_test/` + [`hand_viewer/`](hand_viewer/) | Show the tactile sensor values on the PC screen | none | yes |
| [Servo preparation](#servo-preparation-set-the-ids) | [`servo_id/`](servo_id/) | Set the servo IDs | all types | — |
| [Example 3](#example-3-move-one-finger) | [`sample3_ah_finger_test/`](sample3_ah_finger_test/) | Move one finger | all types | — |
| [Example 4](#example-4-move-the-whole-hand-with-a-3d-view) | [`sample4_ah_demo/`](sample4_ah_demo/), [`sample4_servo_bridge/`](sample4_servo_bridge/) | Move the whole hand and show it in 3D | all types | yes |
| [Example 5](#example-5-sensors-and-servos) | [`sample5_finger_monitor/`](sample5_finger_monitor/) | Move one finger and watch the sensor and servo values | all types | yes |
| [Example 6](#example-6-compute-the-fingertip-position) | [`sample6_fingertip_monitor/`](sample6_fingertip_monitor/) | Compute the fingertip position from the servo angles | all types | — |
| [Example 7](#example-7-move-the-hand-from-a-pc-program) | [`sample7_hand_firmware/`](sample7_hand_firmware/), [`sample7_hand_simple/`](sample7_hand_simple/) | Move the hand from your own Python program | all types (gripping: HLS3606M) | yes |
| [Example 8](#example-8-hold-a-grip-force-hls3606m) | [`sample8_grip_control/`](sample8_grip_control/) | Press an object with one finger at a constant force | HLS3606M only | yes |
| [Example 9](#example-9-pinch-with-the-index-finger-and-thumb-hls3606m) | [`sample9_pinch_control/`](sample9_pinch_control/) | Pinch with two fingers at a constant force | HLS3606M only | yes |
| [Example 10](#example-10-move-the-hand-from-ros-2) | [`sample10_ros2/`](sample10_ros2/) | Move the hand from ROS 2 | all types (gripping: HLS3606M) | yes |

For a hand with the [rotating thumb](../mechanical/ROTATING_THUMB.md), read [Using the rotating thumb](#using-the-rotating-thumb) first.

"All types" means SCS0009, STS3032 and HLS3606M. The [viewer](#viewer-in-detail) (`hand_viewer/`) is shared by all examples.

**Tested on real hardware:** examples 1 and 2 on board v0.7 with one GEN4 sensor, and examples 3 and 4 on board v0.5 with SCS0009 servos (example 4: `ah_demo` and the 3D view in the viewer).
The other examples, the STS3032 and HLS3606M, and the rotating thumb have only been checked by compiling, by calculation or with simulated data.

## Setting up

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software).
2. Add this under File → Preferences → Additional boards manager URLs:
   ```
   https://www.pjrc.com/teensy/package_teensy_index.json
   ```
3. Install **Teensy (for Arduino IDE 2.0.4 or later)** in the Boards Manager (checked with 1.62.0).
4. To use servos, install **FTServo** (by FEETECH, checked with 2.0.0) in the Library Manager.
   If the older **SCServo** library is installed, remove it: both contain `SCServo.h` and clash.
5. To use the viewer and the other PC programs, install [Python](https://www.python.org/downloads/) 3.10 or later.
6. Download this repository (Code → Download ZIP on GitHub, or `git clone`).

### Uploading a sketch

This is the same for every example.

1. **Keep USB-C (PD 9 V) connected** and connect the Teensy's micro-USB to the PC.
   VIN–VUSB is cut, so the board does not run from the micro-USB alone ([Hardware guide](../electronics/README.md#4-soldering)).
2. Open the `.ino` in the example's folder with the Arduino IDE and adjust the settings at the top.
3. Choose Tools → Board → **Teensy 4.0**, Tools → USB Type → **Serial**, and the Teensy under Tools → Port.
4. Press Upload. The first time, the Teensy Loader opens; press the PROG button on the Teensy if needed.

The sketch stays on the Teensy and starts by itself at the next power-on.
**Close or disconnect the viewer and any Python program before uploading**: only one program can use the port.

### Choosing the servo type

Examples with servos choose the servo at the top of the sketch (examples 8 and 9 are for the HLS3606M only and need no choice).

```cpp
// #define SERVO_HLS3606M
// #define SERVO_SCS0009
```

| Servo | What to do |
|---|---|
| SCS0009 (original AmazingHand) | Remove the `//` in front of `// #define SERVO_SCS0009` |
| STS3032 (AmazingHand Enhanced) | Leave it as it is |
| HLS3606M | Remove the `//` in front of `// #define SERVO_HLS3606M` |

### Using the rotating thumb

As they are, the examples move the fixed thumb. For the [rotating thumb](../mechanical/ROTATING_THUMB.md) (right hand with STS3032 or HLS3606M), remove the `//` in front of this line at the top of the sketch of examples 3–7 and 9 before uploading. Choose the servo type as usual.

```cpp
// #define ROTATING_THUMB
```

| Servo | What it does | Range |
|---|---|---|
| ID 7 (the side with the rod) | Bends the thumb | 0–50° |
| ID 8 (the side whose shaft is fixed to the wrist part) | Turns the thumb at its base | 0° (open) to 150° |

The first time:

1. Set the IDs of the thumb servos as in the table.
2. Set `#define ROTATING_THUMB` in example 3 and upload it. Only the thumb moves: it slowly turns 60°, bends 30° and goes back. It should turn towards the palm and bend inwards.
3. If it moves the other way, unplug USB-C at once. Set `THUMB_ROTATION_SIGN` (rotation) or `THUMB_BEND_SIGN` (bend) in `RotatingThumb.h` to `+1`. Each example folder has its own copy of this file, so change it in every example you use. If you also use the PC programs, set `ROTATION_SIGN` and `BEND_SIGN` in `handlib/rotating_thumb.py` to the same values.
4. If the thumb is not fully open and straight at rotation 0°, bend 0°, correct it with `MiddlePos` (in example 3, `MiddlePos_1` is ID 7 and `MiddlePos_2` is ID 8).

The PC programs need this setting:

| Program | Setting |
|---|---|
| Viewer (3D hand, simulated data) | `--rotating-thumb` |
| `hand_simple.py` of example 7 | `--rotating-thumb` |
| `hand.yaml` of example 10 | `rotating_thumb: true` |

Do not use part B of example 4 (the AmazingHand Python examples) with the rotating thumb: their motions are for the fixed thumb. Use example 8 with a finger other than the thumb.

> The directions, the ranges and the clearance to the other fingers come from calculations with the CAD. They have not been checked on a real hand yet.

## Example 1: tactile sensors as text

`paxini_test`: prints the tactile sensor values in the Serial Monitor.

**You need:** the board, the Teensy and 1–4 tactile sensors

### Steps

1. With the power off, plug one sensor into J1 (sensor A).
   The sensor chooses its interface at power-on, so **always switch the power off before plugging or unplugging a sensor**.
2. Open [`sample1_paxini_test/sample1_paxini_test.ino`](sample1_paxini_test/sample1_paxini_test.ino) and set the type of the sensor on each connector in `SENSOR_GEN`:
   `4` = GEN4, `3` = GEN3, `0` = nothing connected. GEN4 and GEN3 can be mixed.
   ```cpp
   //                                 A (J1)  B (J2)  C (J15)  D (J16)
   const uint8_t SENSOR_GEN[PX_MAX] = {4,      4,      4,       4};
   ```
   C (J15) and D (J16) exist from board v0.7.
3. Upload it ([how to](#uploading-a-sketch)) and open the Serial Monitor at 115200 baud.
4. The resultant forces (N) scroll by. Pressing a sensor makes its Fz go negative.
   ```
   A_Fx:0.00 A_Fy:0.05 A_Fz:-1.20 B_Fx:nan B_Fy:nan B_Fz:nan
   ```
   The Serial Plotter shows the same values as a graph.
5. When this works, switch the power off and plug in the other sensors.

### Commands (type and press Enter)

| Input | Action |
|---|---|
| `1` … `4` | Print all taxels of sensor A … D once (85 on GEN4, 52 on GEN3) |
| `c` | Zero all sensors. Do not touch them for about 1 second |
| `p` | Pause / resume |
| `s` | Power status and the number of good and failed reads per sensor |

### If a sensor cannot be read

A sensor that shows `nan` is not being read. Send `s` and look at which number grows.

| Growing number | Meaning | Check |
|---|---|---|
| `no_response` | The sensor does not answer | Cable direction, plug, +5 V. Switch the power off and on |
| `crc_err` | It answers, but the data is damaged | Is 4 / 3 in `SENSOR_GEN` right? If so, lower `PX_SPI_HZ` at the top of `Paxini.h`, e.g. to `500000` |

`PD_PG = HIGH` means that USB-C does not deliver 9 V. Use a charger or power bank that supports 9 V PD.

## Example 2: tactile sensors in the viewer

With the same sketch as example 1, the PC viewer `hand_viewer` shows the force at each taxel and the resultant force.

![Tactile sensors in the viewer (simulated data)](images/sample2_viewer.png)

### 1. Set up the viewer (once)

Open PowerShell and run these in the folder of the downloaded repository.

```powershell
cd software\hand_viewer
```
```powershell
python -m venv .venv
```
```powershell
.venv\Scripts\python -m pip install -r requirements.txt
```

### 2. Add the taxel coordinate table

Copy `PX6AX-GEN4-DP-S2015-Elite.xlsx` from the "Coordinates of Taxels" folder of Paxini's product bundle into the
`hand_viewer` folder (next to `hand_viewer.py`). It is Paxini's file, so it is not in this repository.
The viewer also runs without it, but then draws the taxels on a grid that differs from the real sensor.

### 3. Try the screen (no board)

You can try the screen with simulated data, without the board.

```powershell
.venv\Scripts\python hand_viewer.py --demo sensor
```

### 4. See the sensor values

1. Upload the sketch of [example 1](#example-1-tactile-sensors-as-text) (if it is not on the Teensy already).
2. **Close the Serial Monitor and the Serial Plotter** of the Arduino IDE. While they are open, the viewer cannot use the port.
3. Check that USB-C (PD 9 V) and the Teensy's micro-USB are connected, and start the viewer.
   ```powershell
   .venv\Scripts\python hand_viewer.py
   ```
   It finds the Teensy and connects by itself.
4. If it does not connect, choose the port marked `[Teensy]` under **Port** at the top left and press **Connect**.
5. With nothing touching the sensors, press **Recalibrate (zero)**.
6. Press a sensor: the taxels you press become larger and brighter.

### Reading the screen

| Where | What |
|---|---|
| Upper plots | The taxels seen from above the fingertip. Colour and size = pressing force (Fz), lines = sideways force (Fx, Fy) |
| Lower graphs | Resultant force Fx, Fy, Fz [N] over the last 10 s |
| Bottom line | Receive rate (normally about 83 frames/s), input voltage, PD status, communication errors per sensor |

The buttons you need are **Recalibrate (zero)**, **Freeze view** (pause the display) and **Record CSV** (start / stop recording to `hand_viewer/logs/`).
Close the window to quit. The other functions are in [Viewer in detail](#viewer-in-detail).

## Servo preparation: set the IDs

`servo_id`: finds and changes the ID of a servo.

Every new servo has ID 1. **Before assembly**, set them one at a time to these IDs:

| Finger | Index | Middle | Ring | Thumb |
|---|---|---|---|---|
| ID | 1, 2 | 3, 4 | 5, 6 | 7, 8 |

1. Open [`servo_id/servo_id.ino`](servo_id/servo_id.ino), choose the [servo type](#choosing-the-servo-type) and upload it.
2. Plug **only one** servo into any of the servo connectors J3–J10 on the bottom of the board (they are all the same).
3. Open the Serial Monitor and press Enter: it shows the ID it found.
4. Type the new ID (e.g. `2`) and press Enter.
5. Plug in the next servo and repeat steps 3–4.

If no servo is found, see the check of the power and the servo bus and the hints in the Serial Monitor.

> Reading the ID has been tested on real hardware with the SCS0009. Changing the ID has not.

## Example 3: move one finger

`ah_finger_test`: checks that one finger moves. It repeats close (3 s) → open (1 s) → torque off (3 s).

**You need:** the board, the Teensy and one assembled finger ([IDs set](#servo-preparation-set-the-ids))

1. Plug the two servos into any of J3–J10 (they are all the same).
2. Open [`sample3_ah_finger_test/sample3_ah_finger_test.ino`](sample3_ah_finger_test/sample3_ah_finger_test.ino) and set at the top:
   - the [servo type](#choosing-the-servo-type)
   - `ID_1`, `ID_2`: the IDs of the finger (1 and 2 for the index). With the [rotating thumb](#using-the-rotating-thumb) setting it is the thumb (7 and 8)
   - `MiddlePos_1`, `MiddlePos_2`: offsets from the centre [degrees]. Start with 0
3. Check that nothing is near the finger, then upload. **It starts moving after about 1 second**, and from then on at every power-on.
4. The Serial Monitor shows the angles of the two servos. If it says `no reply`, check the IDs and the plugs.

**To stop:** unplug the USB-C cable (this cuts the servo power). Unplugging only the micro-USB does not stop it.
To keep it from moving at the next power-on, upload another sketch, such as example 1.

> Tested on real hardware with SCS0009 servos.

## Example 4: move the whole hand, with a 3D view

Moves the whole hand (8 servos). There are two ways:

| Way | Sketch | Viewer |
|---|---|---|
| A. On the Teensy alone (start here) | `ah_demo` | Shows the hand in 3D and the servo graphs |
| B. The AmazingHand Python examples, from the PC | `servo_bridge` | Not available (Python uses the port) |

**You need:** the board, the Teensy and the assembled hand (IDs 1–8 set)

### A. On the Teensy alone (ah_demo)

It cycles through open, close, spread, pointing, victory, scissors, pinch and more.

1. Open [`sample4_ah_demo/sample4_ah_demo.ino`](sample4_ah_demo/sample4_ah_demo.ino) and set at the top:
   - the [servo type](#choosing-the-servo-type). With SCS0009, the poses and speeds are also those of the original AmazingHand
   - `Side`: 1 = right hand, 2 = left hand
   - `MiddlePos[8]`: offsets of servos 1–8 from the centre [degrees]
   - `#define ROTATING_THUMB` for the [rotating thumb](#using-the-rotating-thumb). At the end, the thumb then also touches the index, middle and ring fingertips in turn
2. Check that nothing is near the hand, then upload. **It starts moving after about 1 second**, and from then on at every power-on.

**To stop:** press **Finger start/stop** in the viewer or send `m` in the Serial Monitor: the hand goes limp and stops. Do it again to go on.
To cut the power at once, unplug the USB-C cable.

#### Show the hand in 3D

If the viewer is not set up yet, do step 1 of [example 2](#1-set-up-the-viewer-once). With `ah_demo` running, close the Serial Monitor.
In PowerShell, go from the repository folder to the `hand_viewer` folder and start the viewer (from another folder you get an error that `.venv` is not found).

```powershell
cd software\hand_viewer
```
```powershell
.venv\Scripts\python hand_viewer.py --hand3d
```

For SCS0009 (the original AmazingHand), add `--original`.

```powershell
.venv\Scripts\python hand_viewer.py --hand3d --original
```

The graphs of the 8 servos and the 3D hand window open. Check that **the same fingers bend in the same way as on the real hand**. If another finger moves, check the servo IDs.

![3D hand (simulated data)](images/hand3d.png)

- Drag to rotate, use the wheel to zoom. The numbers on the right are the fingertip positions and directions from the wrist ([details](#3d-hand)).
- The **3D hand** button opens the window again.
- If you changed `MiddlePos` in the sketch, pass the same values, e.g. `--middle-pos 3,0,-5,-8,-2,5,-12,0`.
- Without a hand, try the screen with `--demo hand --hand3d`.

> `ah_demo` and the 3D view have been tested on real hardware with SCS0009 servos.

### B. The AmazingHand Python examples (servo_bridge)

With `servo_bridge`, the Teensy works as a USB servo adapter. The AmazingHand Python examples then only need the port name changed.

1. Upload [`sample4_servo_bridge/sample4_servo_bridge.ino`](sample4_servo_bridge/sample4_servo_bridge.ino). It has no settings.
2. Find the Teensy's COM port number under Tools → Port in the Arduino IDE.
3. Install the Python libraries.
   ```powershell
   python -m pip install rustypot numpy
   ```
4. Download the AmazingHand Python examples.

   | Servo | Where | One finger | Whole hand | Middle position |
   |---|---|---|---|---|
   | SCS0009 | [`PythonExample/` on the main branch](https://github.com/pollen-robotics/AmazingHand/tree/main/PythonExample) | `AmazingHand_FingerTest.py` | `AmazingHand_Demo.py` | `AmazingHand_Hand_FingerMiddlePos.py` |
   | STS3032, HLS3606M | [`PythonExample/` on the `Amazing-Hand-Enhanced` branch](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced/AmazingHand_Enhanced/PythonExample) | `AmazingHand-Enhanced_FingerTest.py` | `AmazingHand-Enhanced_Demo_R.py` | `AmazingHand-Enhanced_FingerMiddlePos.py` |

   The speed unit of the HLS3606M is 50 times larger, so divide the speeds in the scripts by 50 (otherwise it runs at full speed).
5. Change `serial_port="COM…"` in the script to your port and run it.
   ```powershell
   python AmazingHand_Demo.py
   ```

The middle positions you find this way can be copied into `MiddlePos` of the sketches here.
**To stop:** press Ctrl+C. If the servos stay stiff, unplug USB-C.

## Example 5: sensors and servos

`finger_monitor`: makes the finger movement of example 3 and shows the tactile sensor and servo values in the viewer.

**You need:** the board, the Teensy, one assembled finger and 1–2 tactile sensors

![Sensors and servos (simulated data)](images/finger_monitor.png)

1. Open [`sample5_finger_monitor/sample5_finger_monitor.ino`](sample5_finger_monitor/sample5_finger_monitor.ino) and set at the top:
   - the [servo type](#choosing-the-servo-type), `ID_1`, `ID_2`, `MiddlePos_1`, `MiddlePos_2` (as in example 3)
   - `PAXINI_GEN`: the sensor type (4 or 3). It reads A (J1) and B (J2), both of the same type
2. Upload it, close the Serial Monitor and start the viewer.
   ```powershell
   .venv\Scripts\python hand_viewer.py
   ```
3. Press **Finger start/stop**: the finger starts moving. Press it again: the finger goes limp and stops.
   **The finger does not move until you press it.**
4. Let the finger press an object: the sensor force and the servo load change together.

| Servo graph | What |
|---|---|
| angle | Angle: solid = present, dashed = goal |
| load | Motor output [%], a rough measure of the torque |
| current | Motor current [mA]. Not checked for the STS3032 and the SCS0009 |

Without a finger, try the screen with `--demo`.
Without the viewer, the Serial Monitor shows the values (`m` start / stop, `c` zero, `s` status, `p` pause).

## Viewer in detail

[`hand_viewer/hand_viewer.py`](hand_viewer/hand_viewer.py) is the PC program shared by all examples. [Example 2](#1-set-up-the-viewer-once) shows how to set it up.
It looks at the data the Teensy sends and shows only the panels and buttons that apply.

| Example | Tactile sensors | Servo graphs | 3D hand | Grip panel |
|---|---|---|---|---|
| 2 (`paxini_test`) | yes (up to 4) | | | |
| 4 (`ah_demo`) | | yes (8) | yes | |
| 5 (`finger_monitor`) | yes (A, B) | yes (2) | yes (1 finger) | |
| 7, 10 (`hand_firmware`) | yes (up to 4) | yes (8) | yes | yes |
| 8 (`grip_control`) | yes (A, B) | yes (2) | yes (1 finger) | yes |
| 9 (`pinch_control`) | yes (A, B) | yes (4) | yes (2 fingers) | yes |

### Start options

| Option | What it does |
|---|---|
| (none) | Find the Teensy and connect |
| `--port COM5` | Use this port |
| `--demo sensor` / `finger` / `hand` / `grip` / `pinch` | Simulated data: the screens of examples 2, 5, 7, 8 and 9 (`--demo` alone = `finger`) |
| `--gen 4,4,3,0` | Types of the simulated sensors A–D (4 = GEN4, 3 = GEN3, 0 = none) |
| `--taxels "file"` | Taxel coordinate table. Give it twice when mixing GEN4 and GEN3 |
| `--hand3d` | Open the 3D hand window at the start |
| `--original` | Compute the 3D hand with the dimensions of the original AmazingHand (SCS0009) |
| `--rotating-thumb` | 3D hand and simulated data with the [rotating thumb](#using-the-rotating-thumb) |
| `--middle-pos 0,0,3,-2,0,0,0,0` | `MiddlePos` of servos 1–8 for the 3D hand; same values as in the sketch |
| `--ros` | Receive from ROS 2 ([example 10](#example-10-move-the-hand-from-ros-2)) |

### Buttons

| Button | Action |
|---|---|
| Connect / Disconnect | Connect or disconnect. After an upload or a replug it reconnects by itself |
| Recalibrate (zero) | Zero the sensors. Press it with nothing touching them |
| Finger start/stop | Start / stop the motion (`ah_demo` of example 4, example 5). Stopping switches the torque off |
| 3D hand | Open the 3D hand window |
| Record CSV | Start / stop recording |
| Freeze view | Pause the display |
| taxel numbers, shear gain | Show the taxel numbers; length of the sideways force lines |

### Tactile sensor panels

GEN4 (85 taxels) and GEN3 (52 taxels) are each shown in their own layout, also when mixed.
For GEN3 the viewer looks for `PX6AX-GEN3-DP-S2015-Elite.xlsx`; use `--taxels` if the name differs (GEN3 has not been tried on a real sensor).

The taxel order is assumed to be the order of the table. Press one spot of the fingertip and check that the same spot reacts on the map.

### Grip panel

Appears with examples 7–10. It has **Grip**, **Release**, the target force and the PI gains Kp and Ki. The target and the gains can also be changed while gripping.

The graphs show the grip force and its target (dashed), and the current commands. When pinching (examples 7, 9 and 10), they also show the force of each finger and a side view of the two fingers.
In the side view each finger starts at its own base, so it does not show how the fingers are placed in the hand; use the 3D hand for that.

### 3D hand

Shows the finger shapes computed from the servo angles in a 3D view with the wrist as the origin, with numbers. Fingers without data are not drawn. The three short lines at each fingertip are its axes. The view is a right hand; the left hand is not supported.

| | Wrist frame (right hand, mm) | Fingertip frame |
|---|---|---|
| Origin | Centre of the wrist flange (the face that mounts to the arm) | Centre of the fingertip sensor pad |
| x (red) | From the index towards the ring finger | y × z |
| y (green) | From the wrist towards the fingertips | Pointing direction of the finger |
| z (blue) | Towards the back of the hand | Nail side (the pad faces −z) |

In the numbers, `direction` is the pointing direction (y) and `pad normal` the direction the pad faces (−z), both in the wrist frame.
The finger bases come from the screw holes in the hand's CAD (Enhanced):

| Finger | Base (MCP) [mm] | Direction when straight |
|---|---|---|
| Index | −24.5, 107.2, 11.5 | 0, 1, 0 |
| Middle | 8.3, 101.2, 11.5 | 0.052, 0.999, 0 |
| Ring | 40.5, 90.1, 11.5 | 0.122, 0.992, 0 |
| Thumb | −24.5, 34.7, −28.1 | −0.342, 0, −0.940 (palm side) |

> The view has been tried on a real hand with SCS0009 servos, but the accuracy of the fingertip positions has not been measured. The two thumb servos are assumed to be arranged as in the index finger.
> If they are not, the thumb's sideways direction is mirrored in the view.

With the rotating thumb (`--rotating-thumb`), the base of the thumb moves with the rotation. The faint line is the rotation axis, and `rot` in the numbers is the rotation angle.

`HandModel().forward(8 servo angles)` in `handlib/hand_model.py` does the same computation for your own program (`HandModel(rotating_thumb=True)` for the rotating thumb).

### CSV contents

**Record CSV** saves to `hand_viewer/logs/hand_YYYYMMDD_HHMMSS.csv`. One row is one cycle (12 ms); columns without data are empty.

| Columns | Contents |
|---|---|
| `pc_time`, `seq`, `t_us` | PC time, number, Teensy time [µs] |
| `A_ok`, `A_Fx_N`, `A_Fy_N`, `A_Fz_N` | Sensor A: read OK, resultant force [N] |
| `A_t1_fx` … `A_t85_fz` | Sensor A: raw value of each taxel (up to `A_t52_fz` on GEN3) |
| `B_…`, `C_…`, `D_…` | The same for the other sensors (no columns for unused sensors) |
| `servo_seq`, `phase` | Number of the servo data, motion (`stop`, `close`, `open`, `torque off`, `demo`; the grip state in the grip examples) |
| `S1_id`, `S1_ok`, `S1_torque` | First servo: ID, read OK, torque on |
| `S1_goal_deg`, `S1_pos_deg`, `S1_speed_dps` | Goal and present angle [deg from the centre], speed [deg/s] |
| `S1_load_pct`, `S1_current_mA`, `S1_volt_V`, `S1_temp_C` | Load, current, voltage, temperature |
| `S2_…` to `S8_…` | The same for the 2nd to 8th servo |
| `grip_state`, `grip_target_N`, `grip_force_N` | Grip state, target, grip force |
| `grip_iflex_mA`, `grip_i1_mA`, `grip_i2_mA` | PI output, current command of each servo |
| `grip_flex_deg`, `grip_abd_deg`, `grip_kp`, `grip_ki` | Flexion and sideways angle, gains |
| `grip_f_index_N`, `grip_f_thumb_N`, `grip_tip_index_x_mm` to `grip_tip_thumb_z_mm` | Pinching: force of the index and the thumb, fingertip positions |

## Example 6: compute the fingertip position

`fingertip_monitor`: move the finger by hand, and the Serial Monitor shows the joint angles and the fingertip position computed from the servo angles.

**You need:** the board, the Teensy and one assembled finger

1. Open [`sample6_fingertip_monitor/sample6_fingertip_monitor.ino`](sample6_fingertip_monitor/sample6_fingertip_monitor.ino) and set the [servo type](#choosing-the-servo-type), `ID_1`, `ID_2`, `MiddlePos_1` and `MiddlePos_2` (as in example 3).
   With SCS0009 it uses the dimensions of the original AmazingHand.
2. Upload it and open the Serial Monitor. The servos are limp, so you can move the finger by hand.
3. Ten times a second it prints:
   ```
   servo angles | MCP, PIP, sideways angle [deg] | fingertip x, y, z [mm] | computing time
   ```
4. Send `t` to hold the present pose, and again to let go.

The origin is the base of the finger (MCP); y points along the straight finger, z towards the back of the hand, and x towards the first servo.
With the [rotating thumb](#using-the-rotating-thumb) setting it prints the rotation, bend and PIP angles, and the fingertip position in a frame that turns with the thumb. `HandModel(rotating_thumb=True)` on the PC gives the position seen from the wrist.

You can use the same computation in your own programs:

- **Teensy:** copy `FingerKinematics.h` into your sketch folder.
  ```cpp
  #include "FingerKinematics.h"
  FingerKinematics fk;            // for SCS0009: fk.useOriginal(); in setup()
  FingerPose p;
  fk.forward(a1, a2, p);          // servo angles [deg] -> p.tip[0..2], p.mcp, p.pip, p.abd
  ```
- **PC:** use [`finger_kinematics.py`](handlib/finger_kinematics.py) in the `handlib` folder.
  ```python
  from finger_kinematics import Finger
  r = Finger().forward(80, -80)   # for SCS0009: Finger.original(). r["tip"], r["mcp"], r["pip"], r["abd"]
  ```

The method and its accuracy are in the [reference](REFERENCE.md#fingertip-position).

## Example 7: move the hand from a PC program

A Python program on the PC moves the whole hand and receives the sensor and servo values. **It does not use ROS.**

The difference from examples 4 and 5 is **where the program that decides the motion runs**:

| | What decides the motion | To change the motion | Use it for |
|---|---|---|---|
| `ah_demo` (example 4), `finger_monitor` (example 5) | The sketch on the Teensy, with a fixed motion | Edit the sketch and upload it | Checking that the hand works |
| `hand_simple.py` (this example) | The Python program on the PC. `hand_firmware` on the Teensy only follows its commands and sends the values back | Edit the Python file; no upload | A starting point for your own program |

**You need:** the board, the Teensy, the assembled hand and tactile sensors (pinching needs HLS3606M servos and the index and thumb sensors)

### Running it

1. Open [`sample7_hand_firmware/sample7_hand_firmware.ino`](sample7_hand_firmware/sample7_hand_firmware.ino), set these at the top and upload it. The hand does not move yet (the torque is off).
   - the [servo type](#choosing-the-servo-type), `Side`, `MiddlePos[8]` (as in example 4)
   - `SENSOR_GEN` (as in example 1; at first only A and B are GEN4)
   - `SENSOR_INDEX`, `SENSOR_THUMB`: connector of the index and the thumb sensor (0 = A, 1 = B)
2. In PowerShell, go to the folder `software\sample7_hand_simple` and install the libraries.
   ```powershell
   python -m pip install pyserial numpy
   ```
3. Try it with the simulated hand first.
   ```powershell
   python hand_simple.py --fake
   ```
4. Close the Serial Monitor and the viewer, check that nothing is near the hand, and run it on the real hand.
   ```powershell
   python hand_simple.py
   ```
   With the [rotating thumb](#using-the-rotating-thumb), add `--rotating-thumb` in both steps 3 and 4.

It opens the hand → bends the index and middle fingers by 30° → opens → pinches with the index and the thumb at 1 N, then 2 N → releases → torque off, and prints the servo angles and fingertip forces.
With SCS0009 and STS3032 only the pinch is refused; the rest works. **To stop:** press Ctrl+C; the torque goes off and it quits.

### Writing your own program

The easiest way is to edit [`hand_simple.py`](sample7_hand_simple/hand_simple.py). It uses `HandClient` from `hand_protocol.py` in the `handlib` folder.

```python
from hand_protocol import HandClient, GRIP_PINCH
hand = HandClient().start()                 # or a port such as "COM5"; "fake" = simulated hand
hand.torque([True] * 8)                     # torque on
hand.move([30, -30, None, None, None, None, None, None], speed_dps=200)   # angles of servos 1-8 [deg]; None = leave
hand.servos, hand.sensors, hand.grip        # latest values
hand.start_grip(GRIP_PINCH, 1.0)            # pinch at 1 N (HLS3606M only)
hand.release(); hand.close()
```

The [rotating thumb](#using-the-rotating-thumb) can be moved by its rotation and bend angles:

```python
hand.move_thumb(rotation=62, bend=30, speed_dps=120)        # rotation 0-150 deg, bend 0-50 deg
```

`HandClient` and the viewer cannot use the port at the same time. With `hand_firmware` on the Teensy, you can also connect only the viewer to watch the values or press **Grip**.

## Example 8: hold a grip force (HLS3606M)

`grip_control`: presses an object with one finger and keeps the force measured by the tactile sensor at a target.
It commands the motor current, so it **works only with the HLS3606M** (the SCS0009 and STS3032 have no current mode).

**You need:** the board, the Teensy, one assembled finger (HLS3606M) and its fingertip sensor

![Grip-force control (simulated data)](images/grip_control.png)

1. Open [`sample8_grip_control/sample8_grip_control.ino`](sample8_grip_control/sample8_grip_control.ino), set these at the top and upload it.
   - `ID_1`, `ID_2`, `MiddlePos_1`, `MiddlePos_2` (as in example 3)
   - `SENSOR`: connector of the fingertip sensor (0 = A, 1 = B); `PAXINI_GEN`: sensor type (4 or 3)
2. Close the Serial Monitor and start the viewer (`.venv\Scripts\python hand_viewer.py`).
3. With nothing touching the sensor, press **Recalibrate (zero)**.
4. Set a small target (0.5–1 N), hold a soft object in front of the finger and press **Grip**. The finger closes slowly and changes to force control when it touches the object.
   **If the finger opens as soon as it touches the object**, press **Release**, set `CURRENT_SIGN` to `-1` in the sketch and upload it again.
5. If it follows slowly, raise Ki; if it oscillates, lower Kp and Ki.
6. Press **Release** to let go.

**It lets go by itself when:** sensor or servo data is lost, the force exceeds 8 N, the finger closes past 85°, or 30 s have passed. It also opens again if it closes fully without touching anything.

| Setting (top of the sketch) | Default | Meaning |
|---|---|---|
| `targetN`, `Kp`, `Ki` | 1.0 N, 80 mA/N, 300 mA/N/s | Target force and gains; can be changed in the viewer |
| `I_MAX_MA` | 800 mA | Maximum closing current (the HLS3606M goes up to about 1.3 A) |
| `F_CONTACT_N` | 0.3 N | Force that counts as contact |
| `F_ABORT_N`, `FLEX_LIMIT_DEG`, `GRIP_TIMEOUT_MS` | 8 N, 85°, 30 s | When it lets go by itself |
| `APPROACH_SPEED`, `APPROACH_LIMIT` | 1.5 rad/s, 80 (520 mA) | Speed and current limit until contact |

Without a finger, try the screen with `--demo grip`. The Serial Monitor alone also works (`g` grip, `r` release, `F2.0` target, `P80` Kp, `I300` Ki, `c` zero, `s` status, `p` pause).

> Not tested with servos yet. The gains are starting values.

## Example 9: pinch with the index finger and thumb (HLS3606M)

`pinch_control`: pinches an object with the index finger and the thumb and keeps the force at a target. Like example 8, it is **for the HLS3606M only**.
**Try example 8 first to find the right `CURRENT_SIGN`.**

**You need:** the board, the Teensy, the assembled hand (HLS3606M) and the index and thumb sensors

![Pinching (simulated data)](images/pinch_control.png)

1. Open [`sample9_pinch_control/sample9_pinch_control.ino`](sample9_pinch_control/sample9_pinch_control.ino), set these at the top and upload it.
   - `Side`: 1 = right hand, 2 = left hand
   - `IDX_1`, `IDX_2`, `THB_1`, `THB_2`: IDs of the index and the thumb (1, 2, 7, 8)
   - `IDX_MID_1`, `IDX_MID_2`, `THB_MID_1`, `THB_MID_2`: offsets from the centre [degrees] (same values as `MiddlePos` in example 4)
   - `SENSOR_INDEX`, `SENSOR_THUMB`: sensor connectors (0 = A, 1 = B); `PAXINI_GEN`
   - `CURRENT_SIGN`: the value found in example 8
2. Start the viewer and use it as in steps 3–6 of example 8.

Both fingers close together. When either touches the object, the thumb stops and holds its position, and the index finger adjusts the force. The grip force is the mean of the two sensors.
If the two fingertips do not meet well, adjust the angles in `IDX_PINCH` and `THB_PINCH_R` (`THB_PINCH_L` for the left hand).
With the [rotating thumb](#using-the-rotating-thumb), `thumbBendServo(38)` in `THB_PINCH_R` is the bend angle and `thumbRotationServo(62)` the rotation angle.

Without a hand, try the screen with `--demo pinch`.

> Not tested with servos yet.

## Example 10: move the hand from ROS 2

The `hand_bridge` node on the PC offers the hand as ROS 2 topics and services. This suits combining it with an arm or a camera, or recording with rosbag2.
If you only want to move the hand, example 7 is simpler.

```
Teensy (hand_firmware of example 7) -- USB --> hand_bridge node -- topics, services --> your nodes, viewer, RViz, rosbag2
```

**You need:** everything from example 7, and Ubuntu 24.04 + ROS 2 Jazzy (WSL2 on Windows)

### Setup

1. Upload `hand_firmware` to the Teensy as in step 1 of [example 7](#running-it).
2. On Windows, pass the Teensy's USB to WSL2 with [usbipd-win](https://github.com/dorssel/usbipd-win) (PowerShell as administrator).
   ```powershell
   usbipd list
   ```
   ```powershell
   usbipd bind --busid 2-3
   ```
   ```powershell
   usbipd attach --wsl --busid 2-3
   ```
   Replace `2-3` with the Teensy's BUSID from `list`. `bind` is needed once, `attach` every time you plug it in.
3. In Ubuntu, add yourself to the `dialout` group and log in again (to open the port).
   ```bash
   sudo usermod -aG dialout $USER
   ```
4. Build the packages. They also use the `handlib` folder, so clone the whole repository.
   ```bash
   mkdir -p ~/eh_ws/src && cd ~/eh_ws/src
   git clone https://github.com/m-va/EnchantingHand
   cd ~/eh_ws && source /opt/ros/jazzy/setup.bash && colcon build
   source install/setup.bash
   ```
5. If you changed `MiddlePos`, set `middle_pos` in [`sample10_ros2/enchanting_hand/config/hand.yaml`](sample10_ros2/enchanting_hand/config/hand.yaml) to the same values.
   For the original AmazingHand (SCS0009), set `original_hand: true`; for the [rotating thumb](#using-the-rotating-thumb), `rotating_thumb: true`.

### Running

```bash
ros2 launch enchanting_hand hand.launch.py fake:=true      # simulated hand (no hardware)
ros2 launch enchanting_hand hand.launch.py                 # real hand
```

Move it from another terminal:

```bash
ros2 service call /hand/torque std_srvs/srv/SetBool "{data: true}"        # torque on
ros2 topic pub --once /hand/joint_commands trajectory_msgs/msg/JointTrajectory \
  "{joint_names: [middle_1, middle_2], points: [{positions: [0.5, -0.5]}]}"     # bend the middle finger
ros2 service call /hand/grip enchanting_hand_msgs/srv/Grip "{mode: 1, target: 1.5, kp: 0.0, ki: 0.0}"   # pinch (HLS3606M)
ros2 service call /hand/release std_srvs/srv/Trigger                      # release
ros2 service call /hand/torque std_srvs/srv/SetBool "{data: false}"       # torque off
```

To record:

```bash
ros2 bag record /hand/joint_states /hand/index/wrench /hand/thumb/wrench /hand/grip_state /tf /tf_static
```

### With the viewer

With `hand_bridge` running, run this in the same Ubuntu (the first two lines only once).

```bash
sudo apt install python3-venv
python3 -m venv --system-site-packages ~/eh_venv && ~/eh_venv/bin/pip install pyqtgraph PySide6-Essentials pyserial numpy PyOpenGL
cd ~/eh_ws/src/EnchantingHand
~/eh_venv/bin/python software/hand_viewer/hand_viewer.py --ros
```

The servo goal, load, voltage and temperature are not in the topics and stay empty.

### Topics and services

| Name | Type | Contents |
|---|---|---|
| `/hand/joint_states` | `sensor_msgs/JointState` | 8 servos `index_1` to `thumb_2`: angle [rad from MiddlePos], speed [rad/s], current [A] (in effort) |
| `/hand/<sensor>/wrench` | `geometry_msgs/WrenchStamped` | Resultant force [N]. `<sensor>` is `index`, `thumb`, `middle`, `ring` for A to D (`sensor_names` in `hand.yaml`) |
| `/hand/<sensor>/taxels` | `enchanting_hand_msgs/Taxels` | Raw value of each taxel |
| `/hand/grip_state` | `enchanting_hand_msgs/GripState` | Grip state, target, grip force, current, gains |
| `/diagnostics` | `diagnostic_msgs/DiagnosticArray` | Input voltage, PD, sensor communication errors |
| `/tf`, `/tf_static` | | `<finger>_tip`, `<finger>_pip` and `<finger>_base` seen from the wrist `hand_wrist`; same frames as the [3D hand](#3d-hand). `thumb_base` of the rotating thumb moves with the thumb |
| `/hand/joint_commands` (input) | `trajectory_msgs/JointTrajectory` | Goal angles [rad] and speeds [rad/s]; only the last point is used. Rotating thumb: `thumb_1` is the bend servo, `thumb_2` the rotation servo |
| `/hand/torque` (service) | `std_srvs/SetBool` | Torque of all 8 servos on / off |
| `/hand/grip` (service) | `enchanting_hand_msgs/Grip` | Start a grip: mode (0 one finger, 1 pinch), target [N], Kp, Ki (0 = unchanged). While gripping it changes the target and gains |
| `/hand/release`, `/hand/recalibrate` (services) | `std_srvs/Trigger` | Release; zero the sensors (only while not gripping) |

> Checked only with the simulated hand in WSL2. Whether the sensor's force axes match the fingertip frame has not been checked either.

---

The stream format, servo differences and the computation methods are in the [software reference](REFERENCE.md).

[← Top page](../README.md)
