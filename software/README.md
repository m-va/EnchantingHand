English | [日本語](README.ja.md) · [← Top page](../README.md)

# Software (Software guide)

Programs for the Teensy on the palm board and for the PC: a tactile sensor test and viewer, the AmazingHand servo examples,
grip control, and programs that run the whole hand from the PC or ROS 2.

## Try it

First, run the board and the Teensy with the tactile sensors and with the servos of one finger (examples 1 and 2). This works before the board goes into the hand.

### Preparation: Teensy development environment

1. Install [Arduino IDE 2](https://www.arduino.cc/en/software).
2. Add the following to File → Preferences → Additional boards manager URLs:
   ```
   https://www.pjrc.com/teensy/package_teensy_index.json
   ```
3. Install **Teensy (for Arduino IDE 2.0.4 or later)** in the Boards Manager (tested with 1.62.0).

### Reading the tactile sensors

#### Example 1: sensor values as text (paxini_test)

1. Open [`paxini_test/paxini_test.ino`](paxini_test/paxini_test.ino).
   Set the sensor on each connector in `SENSOR_GEN` near the top: `4` = GEN4, `3` = GEN3, `0` = nothing plugged in.
   **GEN4 and GEN3 can be mixed.** Sensors A (J1) and B (J2) are on every board; the board v0.7 adds C (J15) and D (J16),
   so up to 4 sensors (see [Mixing GEN4 and GEN3, up to 4 sensors](#mixing-gen4-and-gen3-up-to-4-sensors)).
2. Select Tools → Board → **Teensy 4.0** and Tools → USB Type → **Serial**.
3. Connect power. **With USB-C (PD 9 V) connected**, connect the Teensy's micro-USB to the PC.
   Because VIN–VUSB is cut, micro-USB alone does not power the board ([Hardware guide](../electronics/README.md#4-soldering)).
4. Press Upload. The first time, Teensy Loader opens; press the PROG button if needed.

The sensor chooses its interface (SPI) at the moment it is powered. **Turn the power off before plugging or unplugging a sensor.**
Start with only sensor A (J1) connected, and add the others (B = J2; C = J15, D = J16 on v0.7) once A reads correctly.

Open the Serial Monitor at 115200 baud. At startup you see lines like:

```
# Paxini PX6AX test, sensors: A GEN4 (85 taxels) B GEN4 (85 taxels) C GEN4 (85 taxels) D GEN4 (85 taxels)
# commands: 1-4 = taxel dump of A-D, c = recalibrate, ...
# power: VIN_RAW = 9.02 V, PD_PG = LOW (PD OK)
# sensor A: GEN4 ok=0 crc_err=0 no_response=0
```

After that, the resultant force of the sensors in use (`SENSOR_GEN` not 0; in N, 0.05 N steps) streams at 50 Hz. The Serial Plotter can graph it directly.

```
A_Fx:0.00 A_Fy:0.05 A_Fz:-1.20 B_Fx:nan B_Fy:nan B_Fz:nan
```

Pressing a sensor moves Fz in the negative direction.

##### Commands (type and press Enter)

| Input | Action |
|---|---|
| `1` … `4` | Print all taxels (85 on the GEN4, 52 on the GEN3; raw Fx Fy Fz) of sensor A … D once (`a` / `b` also work for A / B) |
| `c` | Recalibrate (zero) all sensors. Don't touch them for about 1 s while it runs |
| `p` | Pause / resume output |
| `s` | Power status and per-sensor counts of successful reads and errors |
| `B` / `T` | Switch to binary output for the PC viewer / back to text |

##### If a sensor cannot be read

A sensor that prints `nan` is not being read. Use `s` to see why.

| Count that increases | Meaning | What to check |
|---|---|---|
| `no_response` | The sensor does not answer | Cable orientation and seating, +5 V. Power-cycle. Nothing plugged in there: set its `SENSOR_GEN` to `0` |
| `crc_err` | It answers but the data is corrupted | Lower `PX_SPI_HZ` at the top of `Paxini.h`, e.g. to `500000`. A GEN3 sensor set as `4` (or the other way round) also gives errors or wrong values |

`PD_PG = HIGH` means USB-C PD was not negotiated (check that the charger or power bank supports 9 V).

##### What it sends to the viewer

When the [PC viewer](#pc-viewer-paxini_viewer) connects, `paxini_test` stops printing text and streams:

| Data | Period | Shown in the viewer |
|---|---|---|
| Sensors (type 6): resultant and all taxels of every sensor in use, with its generation | 12 ms | One panel per sensor (taxel map, resultant plot) |
| Status (type 2): input voltage, PD, per-sensor counts | 1 s | The line at the bottom of the window |

It sends no servo data, so no servo graphs or buttons appear.

### Moving one finger

#### Setting the servo IDs (servo_id)

New servos all have ID 1. Set the two servos of the finger to 1 and 2 (for the whole hand: index 1–2, middle 3–4, ring 5–6, thumb 7–8).

1. In the Arduino IDE Library Manager, install **FTServo** (by FEETECH; tested to compile with 2.0.0).
   If the older **SCServo** library is installed, uninstall it: both provide `SCServo.h`.
2. Open [`servo_id/servo_id.ino`](servo_id/servo_id.ino) and choose the servo type at the top.
   - **SCS0009**: remove the `//` in front of `// #define SERVO_SCS0009`.
   - **STS3032**: leave it as it is.
   - **HLS3606M**: remove the `//` in front of `// #define SERVO_HLS3606M`.
3. Connect USB-C (PD 9 V) and the Teensy's micro-USB, and upload (Teensy 4.0, USB Type **Serial**).
4. Plug **only one** servo into any of the servo connectors J3–J10 on the bottom of the board (any connector works). Open the Serial Monitor and press Enter: it lists the IDs found.
5. Type the new ID (e.g. `2`) and press Enter.
6. Plug in the next servo instead and repeat 4–5.

The Serial Monitor also shows the power (about 9 V?) and a check of the servo bus. If no servo is found, follow the hints it prints.

> Reading the IDs was tested on real hardware with SCS0009 servos and an earlier version of the board. Changing an ID, and the STS3032 and HLS3606M: compiled only.

#### Example 2: one finger (ah_finger_test)

Build one index finger (servo IDs 1 and 2, see [setting the IDs](#setting-the-servo-ids-servo_id)) and run it from the Teensy alone. It repeats close → open → torque off
and prints the servo positions to the Serial Monitor.

1. Plug the two servos into any of the servo connectors J3–J10 on the bottom of the board. All 8 are on one bus, so any connector works.
2. Connect USB-C (PD 9 V); the servos run from the board's 6 V rail. Connect the Teensy's micro-USB to the PC as well.
3. Open [`ah_finger_test/ah_finger_test.ino`](ah_finger_test/ah_finger_test.ino) and choose the servo type at the top.
   - **SCS0009**: remove the `//` in front of `// #define SERVO_SCS0009`. The finger then closes to 90°, as in the original example.
   - **STS3032**: leave it as it is.
   - **HLS3606M**: remove the `//` in front of `// #define SERVO_HLS3606M`.
4. Check `ID_1`, `ID_2` (1, 2) and `MiddlePos_1`, `MiddlePos_2` (offset from the centre in degrees; 0 to start) at the top, and upload (Teensy 4.0, USB Type **Serial**).
5. The Serial Monitor shows the positions of the two servos (degrees from the centre). If it says `no reply`, check the IDs and that the plugs are in.

> **Tested on real hardware** with SCS0009 servos and an earlier version of the board. STS3032 and HLS3606M: compiled only.

`ah_finger_test` only prints text to the Serial Monitor and sends nothing to the viewer (nor does `servo_id`).

The rest of this page has three parts:

- **[PC viewer](#pc-viewer-paxini_viewer)**: the PC program for looking at the data, shared by all examples
- **[About the software](#about-the-software)**: list of programs, with or without ROS 2, and reference material such as the stream format
- **[Steps](#steps)**: servo examples → grip control → the whole hand from the PC or ROS 2

## PC viewer (paxini_viewer)

[`software/paxini_viewer/paxini_viewer.py`](paxini_viewer/paxini_viewer.py)

A PC program that shows the data from the Teensy sketches or from ROS 2 as graphs and pictures. There is not one viewer per
example: **this one viewer shows all of them**. It looks at the kinds of data that arrive and shows only the panels and
buttons they need. Each example says what its sketch sends to the viewer.

![PC viewer (demo mode, 4 sensors)](images/paxini_viewer.png)

### Installation

With Python 3.10 or later:

```powershell
cd software/paxini_viewer
python -m venv .venv
.venv\Scripts\pip install -r requirements.txt
```

### Running

```powershell
.venv\Scripts\python paxini_viewer.py            # find and connect to the Teensy automatically
.venv\Scripts\python paxini_viewer.py --port COM5
.venv\Scripts\python paxini_viewer.py --demo     # try it without hardware (table below)
.venv\Scripts\python paxini_viewer.py --ros      # data from ROS 2 ("With ROS 2" below)
.venv\Scripts\python paxini_viewer.py --demo hand --hand3d   # open the 3D hand ("3D hand" below)
```

On connecting to a Teensy, the viewer sends `B` to switch the sketch to binary output; on closing, it sends `T` to switch
back to text. It reconnects by itself after you upload a sketch or replug the USB cable.

Without hardware, `--demo` streams simulated data:

| Option | Simulates |
|---|---|
| `--demo` (`--demo finger`) | `paxini_test` and `finger_monitor` (sensors and the two servos of one finger; Finger start/stop moves it) |
| `--demo grip` | `grip_control` (simulated finger and object) |
| `--demo pinch` | `pinch_control` (simulated index and thumb) |
| `--demo hand` | `hand_firmware` (sensors, 8 servos, grip) |
| add `--gen 4,4,3,0` | Generation of sensors A–D (4 = GEN4, 3 = GEN3, 0 = none); all GEN4 if omitted |

### What arrives and what is shown

| Data ([stream format](#stream-format-teensy--pc)) | Panels and buttons |
|---|---|
| Sensors (type 6, older type 1) | One panel per sensor in use: taxel map (fingertip seen from above; color and dot size = Fz, line = Fx/Fy), resultant Fx/Fy/Fz values and plots of the last 10 s. GEN4 (85 taxels) and GEN3 (52) may be mixed; each is drawn with its own layout |
| Status (type 2) | The line at the bottom: receive rate (about 83 frames/s when normal), dropped frames, input voltage, PD status, error counts per sensor |
| Servos (type 4) | Servo graphs (below) and the **3D hand** button ("3D hand" below). For a sketch that sends no grip data (`finger_monitor`), also the **Finger start/stop** button |
| Grip (type 5) | The grip panel (below) |
| Text (type 3) | Shown in the log (e.g. zeroing done) |

Buttons for any data: **Recalibrate (zero)** (zero the sensors, with nothing touching them), **Record CSV**, **Freeze view**.

#### Servo graphs

Graphs of the last 10 s for every servo sent (2 to 8).

| Graph | Contents |
|---|---|
| angle [deg] | Present position (solid) and goal (dashed), in degrees from the servo centre. No goal while the torque is off |
| load [%] | Drive output to the motor (PWM duty, −100 to 100 %). A rough indication of torque: it jumps when the finger presses on something |
| current [mA] | Motor current. Raw value × 6.5 mA (the HLS / STS3215 unit; not yet checked on the STS3032) |

The line above the graphs also shows the voltage and temperature of each servo. Load and current are measured at the motor,
so they include friction in the linkage and the gears; use the Paxini sensor for the actual contact force.

#### Grip panel

- Buttons and inputs: **Grip**, **Release**, target force, PI gains Kp and Ki (can be changed while gripping). With `hand_firmware`, **Grip** starts a pinch
- Graphs: grip force with the target (dashed), current commands (PI output and the command of each servo)
- For a pinch (`pinch_control`, `hand_firmware`): the force graph also shows \|F\| of the index and the thumb.
  A side view (y–z) shows the index and the thumb as MCP → PIP → fingertip lines with the fingertip track of the last 2 s,
  and the fingertip x, y, z. The sketch computes them from the servo angles with `FingerKinematics.h` (example 7),
  **each in its own finger frame** (the two fingers are not drawn where they are in the hand)

### 3D hand (wrist frame)

When servo data arrives, a **3D hand** button appears. It opens a window with a 3D view in the wrist frame: the four
fingers (MCP → PIP → fingertip lines) computed from the servo angles, and the position and direction of each fingertip,
also as numbers. Drag to turn the view, scroll to zoom. The small three lines at each fingertip are its axes (x red,
y green = pointing direction, z blue = nail side).

![3D hand (simulated hand: index, middle and ring bent, thumb in the pinch pose)](images/hand3d.png)

**Wrist frame** (right hand, mm):

| | |
|---|---|
| Origin | Centre of the wrist flange (the face of Wrist_Interface that mounts on the arm): centre of the 6 screw holes on a 21 mm radius |
| x | Across the palm, from the index towards the ring finger (away from the thumb) |
| y | From the wrist towards the fingertips |
| z | Out of the back of the hand (the palm faces −z) |

The axes are those of the AmazingHand hand CAD (the R- parts); only the origin is moved to the wrist.

**Fingertip frame** (one per finger): origin at the fingertip point (centre of the Paxini GEN4 pad), y = pointing
direction of the distal segment, z = nail side (the pad faces −z), x = y × z. In the table, `direction` is y and
`pad normal` is −z, both in the wrist frame.

**Where the fingers sit** comes from the CAD screw holes: the index, middle and ring finger frames hang under Hand_Plate
(holes F1–F3); the thumb's finger frame is screwed to the palm side of the Wrist_Interface front wall (3 holes in the
wall). The placed frames were checked not to intersect Hand_Plate or Wrist_Interface. Inside each finger the
calculation is that of example 7.

| Finger | Base (MCP) [mm] | Pointing direction (straight finger) |
|---|---|---|
| Index | −24.5, 107.2, 11.5 | 0, 1, 0 |
| Middle | 8.3, 101.2, 11.5 | 0.052, 0.999, 0 |
| Ring | 40.5, 90.1, 11.5 | 0.122, 0.992, 0 |
| Thumb | −24.5, 34.7, −28.1 | −0.342, 0, −0.940 (towards the palm side) |

- The servo IDs decide the finger (1–2 index, 3–4 middle, 5–6 ring, 7–8 thumb); fingers without data are not drawn.
  One-finger sketches such as `finger_monitor` show the index only, `pinch_control` the index and the thumb.
- Over USB, pass the sketch's `MiddlePos` with `--middle-pos` (e.g. `--middle-pos 0,0,3,-2,0,0,0,0`, servos 1–8).
  With ROS 2 it is not needed: the bridge's `middle_pos` applies.
- For the original AmazingHand add `--original` (the middle and ring bases and the wrist face differ slightly).
- `--hand3d` opens the window at start.
- The calculation is in [`handlib/hand_model.py`](handlib/hand_model.py) (Python) and can be used from your own
  programs (`HandModel().forward(8 servo angles)`). The ROS 2 bridge publishes TF with the same calculation (example 9).
- Needs PyOpenGL (in `requirements.txt`).
- Not checked on a real hand yet. In particular, check on the assembled hand which of the thumb's two servos is ID 7
  (assumed: the same order as on the index) and that it is mounted the same way round; otherwise the thumb's sideways
  direction in the view is mirrored.

### Taxel coordinate table

The taxel positions are read from Paxini's product data (`PX6AX-GEN4-DP-S2015-Elite.xlsx` in the "Coordinates of Taxels" folder).
For the GEN3 the viewer looks for `PX6AX-GEN3-DP-S2015-Elite.xlsx` (the GEN3 bundle has not been checked; if the name differs, pass it with `--taxels`).
This file is distributed by Paxini, so it is not in this repository. Use it in one of these ways:

- Copy it into the same folder as `paxini_viewer.py`
- Pass it with `--taxels "<bundle folder>\PX6AX-GEN4-DP-S2015-Elite.xlsx"` (for a GEN4 / GEN3 mix, give `--taxels` twice, once per file)

If it is not found, or its taxel count does not match the sensor, the taxels are laid out on a grid in index order (positions differ from the real sensor).

> The viewer assumes that the order of the data returned by the sensor is the same as the index order of the table.
> Press one spot on the fingertip and check that the same place lights up on the map ("taxel numbers" shows the indices).

### CSV contents

**Record CSV** saves to `logs/paxini_YYYYMMDD_HHMMSS.csv`. One row is one frame (12 ms) and holds the sensors, servos and
grip of the same cycle. Columns of data that does not arrive stay empty.

| Columns | Contents |
|---|---|
| `pc_time`, `seq`, `t_us` | PC time, frame number, Teensy time (µs) |
| `A_ok`, `A_Fx_N`, `A_Fy_N`, `A_Fz_N` | Sensor A read OK, resultant force (N) |
| `A_t1_fx` … `A_t85_fz` | Raw values of sensor A's taxels (Fx, Fy −128 to 127, Fz 0 to 255); up to `A_t52_fz` on the GEN3 |
| `B_...`, `C_...`, `D_...` | The same for the other sensors in use (sensors set to 0 have no columns) |
| `servo_seq`, `phase` | Cycle number of the servo data (same as `seq`), finger phase (`stop`, `close`, `open`, `torque off`) |
| `S1_id`, `S1_ok`, `S1_torque` | Servo ID, read OK, torque on |
| `S1_goal_deg`, `S1_pos_deg`, `S1_speed_dps` | Goal and present position (degrees from centre), speed (deg/s) |
| `S1_load_pct`, `S1_current_mA`, `S1_volt_V`, `S1_temp_C` | Load (%), current (mA, ×6.5), voltage, temperature |
| `S2_...` to `S4_...` | The same for servos 2–4 (of the 8 servos of `hand_firmware`, the first 4 go into the CSV) |
| `grip_state`, `grip_target_N`, `grip_force_N` | Grip state, target, grip force |
| `grip_iflex_mA`, `grip_i1_mA`, `grip_i2_mA` | PI output, current command of each servo |
| `grip_flex_deg`, `grip_abd_deg`, `grip_kp`, `grip_ki` | Flexion and sideways angle, gains |
| `grip_f_index_N`, `grip_f_thumb_N`, `grip_tip_index_x_mm` … `grip_tip_thumb_z_mm` | For a pinch: \|F\| of the index and the thumb, fingertip positions |

### With ROS 2

While the `hand_bridge` node ([example 9](#example-9-the-whole-hand-from-ros-2-hand_firmware-ros2)) runs, `--ros` (or "ROS 2"
in the port list) shows the same screens from the topics, and the buttons call the ROS 2 services. Source ROS 2 and the
workspace first. It needs pyqtgraph and PySide6 in the Python that has rclpy, e.g.:

```bash
sudo apt install python3-venv
python3 -m venv --system-site-packages ~/eh_venv && ~/eh_venv/bin/pip install pyqtgraph PySide6-Essentials
~/eh_venv/bin/python software/paxini_viewer/paxini_viewer.py --ros
```

Servo goal, load, voltage and temperature are not in the ROS 2 topics and stay empty in this mode.
Right after start-up only sensor A's panel may show until the other topics arrive.

## About the software

### Programs

| Example | Folder | Contents |
|---|---|---|
| [viewer](#pc-viewer-paxini_viewer) | [`paxini_viewer/`](paxini_viewer/) | PC viewer (Python), shared by all examples: sensors (taxel maps, resultant), servo and grip graphs, 3D hand in the wrist frame, zeroing, CSV recording; from USB, ROS 2 or simulated data |
| [1](#example-1-sensor-values-as-text-paxini_test) | [`paxini_test/`](paxini_test/) | Teensy 4.0 sketch. Reads the tactile sensors (up to 4, GEN4 and GEN3 may be mixed) over SPI and prints text or streams to the viewer |
| [IDs](#setting-the-servo-ids-servo_id) | [`servo_id/`](servo_id/) | Teensy sketch. Lists the servos on the bus and changes an ID; also checks the power and the servo bus |
| [2](#example-2-one-finger-ah_finger_test) | [`ah_finger_test/`](ah_finger_test/) | Teensy sketch. One-finger test (SCS0009, STS3032, HLS3606M) on the Teensy alone |
| [3](#example-3-the-amazinghand-examples-servo_bridge-ah_demo) | [`servo_bridge/`](servo_bridge/) | Teensy sketch. Makes the Teensy a USB servo adapter, so the AmazingHand Python examples run from the PC |
| [3](#example-3-the-amazinghand-examples-servo_bridge-ah_demo) | [`ah_demo/`](ah_demo/) | Teensy sketch. AmazingHand Enhanced whole-hand demo on the Teensy alone |
| [4](#example-4-finger-test-with-sensor-and-servo-graphs-finger_monitor) | [`finger_monitor/`](finger_monitor/) | Teensy sketch. Runs the finger test and sends the tactile sensors and servo position/load/current to the viewer for graphs and CSV |
| [5](#example-5-grip-force-control-with-the-tactile-sensor-grip_control-hls3606m) | [`grip_control/`](grip_control/) | Teensy sketch. Holds the grip force measured by the fingertip sensor by commanding the HLS3606M motor current (PI control), with graphs and CSV in the viewer |
| [6](#example-6-pinching-with-the-index-finger-and-thumb-pinch_control-hls3606m) | [`pinch_control/`](pinch_control/) | Teensy sketch. Index-thumb pinch: the thumb holds its position, the index keeps the mean force of both fingertip sensors at the target |
| [7](#example-7-fingertip-position-from-the-servo-angles-fingertip_monitor) | [`fingertip_monitor/`](fingertip_monitor/) | Fingertip position and joint angles from the two servo angles of a finger (C++ `FingerKinematics.h`), and a Teensy sketch that shows them while you move the finger |
| [8](#example-8-the-whole-hand-from-a-pc-program-hand_firmware-without-ros-2) | [`hand_firmware/`](hand_firmware/) | Teensy sketch for PC programs and ROS 2: streams all 8 servos and up to 4 sensors, takes position, torque, grip and pinch commands |
| — | [`handlib/`](handlib/) | Python modules shared by the PC programs (no ROS): USB protocol and `HandClient`, simulated hand, finger kinematics, tests |
| [8](#example-8-the-whole-hand-from-a-pc-program-hand_firmware-without-ros-2) | [`examples/`](examples/) | `hand_simple.py`: the smallest PC program that reads and moves the hand without ROS 2 |
| [9](#example-9-the-whole-hand-from-ros-2-hand_firmware-ros2) | [`ros2/`](ros2/) | ROS 2 packages: `enchanting_hand` (bridge node) and `enchanting_hand_msgs` |
| extra | [`linkage_viewer/`](linkage_viewer/) | Extra: side-view simulation of the finger linkage (Python, [Extra: finger linkage viewer](#extra-finger-linkage-viewer)) |

### Using the whole hand from the PC: with or without ROS 2

Both use the same Teensy sketch, `hand_firmware`, and the same
USB link (examples 8 and 9):

| | Without ROS 2 (example 8) | With ROS 2 (example 9) |
|---|---|---|
| PC side | your Python program with `handlib/hand_protocol.py` (`HandClient`), e.g. `examples/hand_simple.py`; the viewer on the USB port | the `hand_bridge` node owns the USB port; other nodes use topics and services; the viewer listens to ROS 2 |
| Needs | Python, pyserial, numpy (Windows, macOS or Linux) | Ubuntu 24.04 + ROS 2 Jazzy (native or WSL2 on Windows) |
| Good for | quick tests, your own scripts, Windows | combining with arms, cameras, MoveIt, recording with rosbag2 |

The single-purpose sketches of examples 1–7 stay as simple examples that need neither.

### Stream format (Teensy → PC)

For writing your own program. After receiving `B`, the Teensy sends these frames:

```
0xA5 0x5A | type (1 byte) | len (2 bytes, little endian) | payload (len bytes) | CRC8
```

CRC8 covers type through the end of payload and uses the same method as the sensor (initial value 0xFF, table lookup).

| type | Period | payload |
|---|---|---|
| 6 data | 12 ms (`paxini_test`, `hand_firmware`) | `seq` u32, `t_us` u32, number of sensors u8 (4), then for sensors A, B, C, D in order: generation u8 (4, 3, 0 = not used), `flags` u8 (bit0 resultant OK, bit1 taxels OK), Fx Fy Fz int16 (0.05 N/LSB), one (Fx int8, Fy int8, Fz uint8) per taxel (85 on GEN4, 52 on GEN3, none for 0). 1061 bytes with 4 GEN4 |
| 1 data | 12 ms (`finger_monitor`, `grip_control`, `pinch_control`) | older form for sensors A and B of one generation: `seq` u32, `t_us` u32, then per sensor the same as type 6 without the generation byte. 532 bytes (GEN4) / 334 bytes (GEN3) |
| 2 status | 1 s | input voltage mV u16, PD_PG u8, then ok, crc_err, no_response (u32) for each sensor (A–D; A and B for type 1 sketches) |
| 3 text | as needed | ASCII message (e.g. recalibration done) |
| 4 servo | 12 ms, before each data frame (`finger_monitor`, `grip_control`, `pinch_control` with 4 servos) | `seq` u32 (same as the data frame that follows), `t_us` u32, phase u8 (0 stop, 1 close, 2 open, 3 torque off), number of servos u8, then per servo 14 bytes: ID u8, flags u8 (bit0 read OK, bit1 torque on, bit2 goal valid), goal, position (2048 = centre, 4096 per turn), speed (steps/s), load (0.1 %), current (raw) as int16, voltage u8 (0.1 V), temperature u8 (°C) |
| 5 grip | 12 ms, between the servo and the data frame (`grip_control`, `pinch_control`) | `seq` u32, `t_us` u32, state u8 (0 idle, 1 approach, 2 grip, 3 release), then int16: target, force (0.01 N), PI output, current command of servo 1 and 2 (mA), flexion, sideways angle (0.1°), Kp (0.1 mA/N), Ki (0.1 mA/N/s); `pinch_control` adds \|F\| of the index and the thumb (0.01 N), then fingertip x y z of the index and the thumb and PIP axis centre x y z of both (0.1 mm, each in its own finger frame, example 7; −32768 = none) |

`hand_firmware` (example 8) sends type 4 for all 8 servos and adds the grip mode (0 one finger, 1 pinch) as the last
int16 of type 5. It also takes these frames **from the PC** (same framing; encoders in `handlib/hand_protocol.py`):

| type | payload |
|---|---|
| 0x10 servo targets | mask u8 (bit k = servo k+1), then for servos 1–8: target int16 (0.1° from MiddlePos), speed u16 (°/s, 0 = maximum) |
| 0x11 torque | mask u8, on-bits u8 |
| 0x12 grip | mode u8 (0 one finger, 1 pinch), target int16 (0.01 N), Kp u16 (0.1 mA/N), Ki u16 (0.1 mA/N/s); 0xFFFF = unchanged. While gripping it changes the target / gains |
| 0x13 release | none |
| 0x14 recalibrate | none (only while idle) |

### Sensor communication (reference)

Communication follows the procedure in Paxini's user manual. The GEN4 and GEN3 differ only in the resultant force and the number of taxels.

| Item | Details |
|---|---|
| SPI | Mode 3, MSB first, 1 MHz (`PX_SPI_HZ` in `Paxini.h`) |
| Select | CS3/CS2/CS1 = 0/1/1 (factory address of the fingertip sensor). All high = deselected |
| Read | `0xFB`, address (2 bytes LE), length (2 bytes LE) → wait 25 µs → 1 status byte + data + CRC8 |
| Resultant (GEN4) | 6 bytes from address 20050 (Fx, Fy, Fz, int16, 0.05 N/LSB) |
| Resultant (GEN3) | 3 bytes from address 1008 (Fx int8, Fy int8, Fz uint8, 0.1 N/LSB). The sketch converts them to the GEN4 unit and sign (pressing makes Fz negative) |
| Taxels | 255 bytes from address 1038 (GEN4, 85 × Fx, Fy, Fz) / 156 bytes (GEN3, 52 taxels) |
| Zeroing | Write `0x79`, 1 to address 3 |

#### Mixing GEN4 and GEN3, up to 4 sensors

The GEN4 and GEN3 use the same connector and pin order, SPI mode, select addresses and read / write commands; only the
resultant force (address and format) and the number of taxels differ. So they can share the SPI bus: every sensor gets
SCK, MOSI and MISO, and its own three CS lines; only the selected sensor drives MISO.
[`Paxini.h`](paxini_test/Paxini.h) (used by `paxini_test` and `hand_firmware`) keeps the generation per sensor
(`SENSOR_GEN`) and sends it in the type 6 data, so the PC side handles any mix.

| Sensor | Connector | CS1, CS2, CS3 (Teensy pins) |
|---|---|---|
| A | J1 | 3, 4, 5 |
| B | J2 | 6, 7, 8 |
| C | J15 (board v0.7) | 9, 10, 20 |
| D | J16 (board v0.7) | 21, 22, 23 |

- Reading the 85 taxels of a GEN4 takes about 2.2 ms at 1 MHz (GEN3 about 1.4 ms), the resultant about 0.2 ms.
  `paxini_test` reads everything of all 4 sensors every 12 ms (about 9 ms with 4 GEN4). `hand_firmware` also reads
  the servos, so it reads the resultant of every sensor each cycle but the taxels of only 2 sensors per cycle, in turn
  (`ARRAYS_PER_CYCLE`): with 3–4 sensors the taxel maps update every 24 ms.
- A sensor that does not answer is retried only every 0.5 s, so a connector set to 4 or 3 with nothing plugged in
  costs almost no time (its `no_response` count grows).
- The single-purpose sketches of examples 4–6 still read sensors A and B of one generation (`PAXINI_GEN`).
- The GEN3 side follows the GEN3 manual and has not been tried on hardware.

### Servo differences and the board's servo bus

**HLS3606M.** The Feetech **HLS3606M** has the same size as the STS3032 and can also be driven by motor current
(constant-current mode, for force control). The Teensy sketches in examples 2–4 work with either servo; choose it
at the top of the sketch (example 2). Differences the sketches handle for you ([`BoardServo.h`](ah_demo/BoardServo.h)):

| | STS3032 | HLS3606M |
|---|---|---|
| Library class (FTServo) | `SMS_STS` | `HLSCL` |
| Position | 4096 steps per turn, centre 2048 | same |
| Speed unit | 1 step/s | 50 steps/s (0.732 rpm) |
| Address 44 | goal time | current limit in position mode / goal current in current mode (6.5 mA per unit). The sketches send `HLS_CURRENT_LIMIT` = 200 (1.3 A) with every move |
| Current reading | ×6.5 mA (assumed) | ×6.5 mA (Feetech example) |

The HLS3606M must be in position mode (mode 0, the factory setting). If you have tried the current mode (`EleMode()`),
set it back with `ServoMode(id)`. With the Python examples (example 3), positions work the same, but speeds are
50 times too fast for the HLS3606M (in practice: full speed); divide the speeds in the scripts by 50.
HLS support is **compiled only, not tested on a servo yet**; the HLS present-speed unit is assumed to be the same as the goal-speed unit.

**Why the AmazingHand Arduino examples need changes.** The board's servo bus is half duplex:

- The Teensy's TX (pin 1) reaches the bus only while pin 2 is high. `Serial1.transmitterEnable(2)` does this automatically.
  Without it, nothing is sent and the servos do not move.
- The RX side (pin 0) always listens to the bus, so every byte the Teensy sends comes back to it.
  This echo has to be removed, or replies from the servos (e.g. position reads) are not understood.

### Extra: finger linkage viewer

[`software/linkage_viewer/linkage_viewer.py`](linkage_viewer/linkage_viewer.py)

A 2D side-view model of one AmazingHand finger. It shows how the servo rod turns the Link,
and how the four-bar linkage (O–O2–D–C) bends the base joint (MCP) and the middle joint (PIP) together.

![Linkage viewer](images/linkage_viewer.png)

- Left: the finger seen from the side. O and O2 are the fixed pivots at the base, C is the PIP axis, D is the pin between the Link and the distal segment, R is the rod's ball joint
- Top right: MCP angle vs. PIP angle (dashed line = 1:1)
- Bottom right: MCP angle vs. rod travel (negative = pulled toward the servo)
- Slider at the bottom: rod travel

Dimensions are taken from the AmazingHand CAD. The servo horn is not modelled and the rod is drawn horizontal. The distal segment length (about 40 mm) is only an estimate for drawing.
It is meant to give a feel for the motion and does not consider the real range of motion or collisions.

```powershell
cd software/linkage_viewer
python -m venv .venv
.venv\Scripts\pip install -r requirements.txt
.venv\Scripts\python linkage_viewer.py                          # open a window
.venv\Scripts\python linkage_viewer.py --rod -4                 # start at a rod travel of -4 mm
.venv\Scripts\python linkage_viewer.py --phi 45 --png out.png   # save the MCP 45° view as an image
```

## Steps

The examples are numbered from the easiest to try.

| Examples | What you need |
|---|---|
| 1, 2 | The board, the Teensy, the tactile sensors and one finger ([Try it](#try-it)) |
| 3 | AmazingHand servos (an assembled finger or hand) |
| 4–7 | Both sensors and servos (5 and 6 need HLS3606M servos) |
| 8, 9 | The assembled hand, run from a PC program or from ROS 2 |

### Moving the servos

Example 3 shows how to run the [AmazingHand](https://github.com/pollen-robotics/AmazingHand) servo examples with this board,
either from the PC (`servo_bridge`) or as a whole-hand demo on the Teensy alone (`ah_demo`).

> These programs compile, but have **not been tested on the real board yet**.

The board works with AmazingHand **Enhanced** (Feetech **STS3032** or **HLS3606M**) and with the **original AmazingHand** (Feetech **SCS0009**).
Steps that depend on the servo are given separately for SCS0009, STS3032 and HLS3606M.

**Servo IDs.** As in AmazingHand: index 1–2, middle 3–4, ring 5–6, thumb 7–8. Set them before assembling
([Setting the servo IDs](#setting-the-servo-ids-servo_id)).
All 8 servo connectors on the board are on one bus, so any servo can go in any connector.

**Power.** The servos run from the board's 6 V rail, so **USB-C (PD 9 V) must be connected**.
Connect the Teensy's micro-USB to the PC as well (for uploading, and for running from the PC).

For the differences between the servo types and why the AmazingHand Arduino examples need changes, see [Servo differences and the board's servo bus](#servo-differences-and-the-boards-servo-bus).

#### Example 3: the AmazingHand examples (servo_bridge, ah_demo)

##### From the PC (servo_bridge)

The Teensy runs [`servo_bridge/servo_bridge.ino`](servo_bridge/servo_bridge.ino) and acts as a USB serial servo
adapter (like the Feetech/Waveshare bus adapters the AmazingHand docs use). It passes bytes between the PC and the
servo bus at 1 Mbps and removes the echo, so the Python examples run unchanged except for the port name.

1. Upload `servo_bridge/servo_bridge.ino` to the Teensy (Teensy 4.0, USB Type **Serial**, as in [example 1](#example-1-sensor-values-as-text-paxini_test)).
2. Find the Teensy's COM port (Arduino IDE Tools → Port, or Device Manager).
3. Install the Python libraries (Python 3.10 or later):
   ```powershell
   python -m venv .venv
   .venv\Scripts\pip install rustypot numpy
   ```
4. Download the AmazingHand Python examples.
   - **SCS0009**: `AmazingHand_FingerTest.py`, `AmazingHand_Demo.py`, `AmazingHand_Hand_FingerMiddlePos.py` from [`PythonExample/`](https://github.com/pollen-robotics/AmazingHand/tree/main/PythonExample) on the main branch.
   - **STS3032**: from the `Amazing-Hand-Enhanced` branch,
     [`AmazingHand-Enhanced_FingerTest.py`](https://github.com/pollen-robotics/AmazingHand/blob/Amazing-Hand-Enhanced/AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_FingerTest.py),
     [`AmazingHand-Enhanced_Demo_R.py`](https://github.com/pollen-robotics/AmazingHand/blob/Amazing-Hand-Enhanced/AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_Demo_R.py) and
     [`AmazingHand-Enhanced_FingerMiddlePos.py`](https://github.com/pollen-robotics/AmazingHand/blob/Amazing-Hand-Enhanced/AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_FingerMiddlePos.py) (centre calibration).
   - **HLS3606M**: the same scripts as for the STS3032. The speed unit is 50 times larger, so divide the speeds in the scripts by 50 (otherwise they run at full speed).
5. In each script, change the port to the Teensy's:
   ```python
   c = Sts3215PyController(  # Scs0009PyController for the SCS0009
           serial_port="COM5",   # <- the Teensy's port
           baudrate=1000000,
           timeout=0.5,
       )
   ```
   The baud rate is ignored by the Teensy (USB); the servo bus always runs at 1 Mbps.
6. Run them:
   ```powershell
   .venv\Scripts\python AmazingHand-Enhanced_FingerTest.py   # one finger (set ID_1, ID_2 in the script)
   .venv\Scripts\python AmazingHand-Enhanced_Demo_R.py       # whole hand (set MiddlePos and Side in the script)
   ```
   For the SCS0009, run `AmazingHand_FingerTest.py` and `AmazingHand_Demo.py`.

Close the Python program before uploading another sketch, because it keeps the COM port open.
While `servo_bridge` is running, other PC tools that talk to Feetech servos over a serial port at 1 Mbps
(e.g. the Feetech FD software for setting IDs) should work the same way (not tested).

##### Whole-hand demo on the Teensy alone (ah_demo)

It runs the demo sequence (open/close, spread, pointing, victory, scissors, pinch …) without a PC. FTServo as installed in [setting the IDs](#setting-the-servo-ids-servo_id).

- **SCS0009**: use [`ArduinoExample/Amazing_Hand_Demo.ino`](https://github.com/pollen-robotics/AmazingHand/tree/main/ArduinoExample) from the main branch with these changes (**not tested**). Its positions and poses can be used as they are.
  1. Copy [`BoardServo.h`](ah_demo/BoardServo.h) next to the sketch.
  2. Replace `SCSCL sc;` in the sketch with these three lines:
     ```cpp
     #define SERVO_SCS0009
     #include "BoardServo.h"
     BoardServo sc;
     ```
  3. Add `Serial1.transmitterEnable(2);` on the line after `Serial1.begin(1000000);`.
- **STS3032**: use [`ah_demo/ah_demo.ino`](ah_demo/ah_demo.ino). Set `Side` (1 right, 2 left), `MiddlePos[8]`, `MaxSpeed` and `CloseSpeed` at the top, and upload.
- **HLS3606M**: as for the STS3032, but remove the `//` in front of `// #define SERVO_HLS3606M` at the top of `ah_demo.ino`.

`MiddlePos` values are offsets in degrees from the servo centre, the same as in the Python examples, so calibration
results from `AmazingHand-Enhanced_FingerMiddlePos.py` (from the PC, above) can be copied as they are.
Speeds are in rad/s, as in Python.

Changes from the AmazingHand examples:

| | AmazingHand `ArduinoExample/` | This folder |
|---|---|---|
| Servo | SCS0009 (`SCSCL`) | STS3032 (`SMS_STS`), HLS3606M (`HLSCL`), SCS0009 (`ah_finger_test` only), FTServo library |
| Position | 1024 steps over 300°, centre around 511 | set in degrees (STS3032 and HLS3606M: 4096 steps over 360°, centre 2048) |
| Poses, timing, speeds | main-branch Arduino values | same as the Enhanced Python examples |
| Bus | `Serial1` only | `Serial1.transmitterEnable(2)` and echo removal ([`BoardServo.h`](ah_demo/BoardServo.h)) |
| Finger test | torque stays on | torque is switched back on at the start of every cycle |

`servo_bridge` and `ah_demo` send nothing to the viewer.

To drive the servos from your own sketch, copy `BoardServo.h` next to it and use `BoardServo`
(the servo type is chosen the same way). `MoveTo()` / `SyncMoveTo()` take positions in the servo's steps (`servoPos()` converts from degrees)
and speeds in steps/s; `Update(id)` reads the feedback block, then `ReadPos(-1)`, `ReadLoad(-1)`, `ReadCurrent(-1)` …
return its values. All other FTServo functions (`EnableTorque()`, and for the HLS3606M `EleMode()`, `WriteEle()` …) can be used directly.

```cpp
// #define SERVO_HLS3606M
#include "BoardServo.h"
BoardServo sc;

void setup() {
  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);   // required on this board
  sc.pSerial = &Serial1;
}
```

### Combining the sensors and the servos

These add the tactile sensors to the finger test of example 2.

#### Example 4: finger test with sensor and servo graphs (finger_monitor)

[`finger_monitor/finger_monitor.ino`](finger_monitor/finger_monitor.ino) runs the finger test of example 2 and,
at the same time, sends the tactile sensors and the two servos to the [PC viewer](#pc-viewer-paxini_viewer).

![Viewer with finger_monitor (demo mode)](images/finger_monitor.png)

1. Install the FTServo library ([setting the IDs](#setting-the-servo-ids-servo_id)) and open `finger_monitor/finger_monitor.ino`.
   Choose the servo type (example 2) and set `ID_1`, `ID_2`, `MiddlePos_1`, `MiddlePos_2` at the top (as in `ah_finger_test`) and `PAXINI_GEN` (4 or 3).
2. Upload it (Teensy 4.0, USB Type **Serial**).
3. Start the viewer.
4. Press **Finger start/stop**: close 3 s → open 1 s → torque off 3 s, repeated. Press it again to stop (torque off).
   The finger does not move until you press the button.

**What it sends to the viewer** (every 12 ms, status every second):

| Data | Shown in the viewer |
|---|---|
| Sensors A and B (type 1, generation `PAXINI_GEN`) | Panels of sensors A and B |
| 2 servos (type 4): goal and present position, speed, load, current, voltage, temperature, finger phase | [Servo graphs](#servo-graphs) and the **Finger start/stop** button |
| Status (type 2) | The line at the bottom |

**Record CSV** adds the servo columns (`phase`, `S1_…`, `S2_…`) to the sensor columns ([CSV contents](#csv-contents)).
`python paxini_viewer.py --demo` runs it with a simulated finger.

Without the viewer, the sketch prints a summary line 10 times a second to the Serial Monitor
(commands: `m` start/stop the finger, `c` zero the sensors, `s` status, `p` pause).

> Compiled and tried with the viewer's demo mode (`--demo`, a simulated finger); **not tested on the real board yet**.

#### Example 5: grip-force control with the tactile sensor (grip_control, HLS3606M)

[`grip_control/grip_control.ino`](grip_control/grip_control.ino) closes one finger on an object and holds the
grip force measured by the fingertip Paxini sensor at a target value, by commanding the motor current of the
two HLS3606M servos (PI control, 83 Hz). It needs **HLS3606M** servos: the STS3032 has no current mode.

![Viewer with grip_control (demo mode, simulated finger)](images/grip_control.png)

How it works:

1. **Approach** (position mode): the finger closes slowly (1.5 rad/s) with a low current limit (520 mA).
2. **Contact**: when the sensor force exceeds 0.3 N, both servos switch to current mode.
3. **Grip**: every 12 ms, PI control turns the force error into a closing current (0–800 mA). It is sent as +I to the first servo and −I to the second (the finger's differential).
   A small extra current, the same on both servos, holds the sideways angle where it was at contact.
4. **Release** (button, or a safety stop): current 0, back to position mode, the finger opens.

Safety stops: sensor or servo data missing for 6 cycles, force over 8 N, the finger closing past 85° (object gone),
30 s in grip. If the approach reaches the closed position without contact, the finger opens again.

Steps:

1. Install the FTServo library ([setting the IDs](#setting-the-servo-ids-servo_id)). Open `grip_control/grip_control.ino` and set at the top:
   `ID_1`, `ID_2`, `MiddlePos_1`, `MiddlePos_2` (as in `ah_finger_test`), `SENSOR` (fingertip sensor of this finger: 0 = A/J1, 1 = B/J2), `PAXINI_GEN`.
2. Upload it and start the viewer. The grip panel appears with **Grip** / **Release**, the target force and the PI gains.
3. **Zero the sensors first** (Recalibrate, with nothing touching them; only accepted while idle).
4. For the first try, use a soft object and a small target (0.5–1 N). Press **Grip**.
   **If the finger opens instead of closing when the grip starts**, press Release and set `CURRENT_SIGN = -1` in the sketch.
5. Change the target and the gains while gripping. Too slow: raise Ki. Oscillating: lower Kp and Ki.

| Setting (top of the sketch) | Default | Meaning |
|---|---|---|
| `targetN`, `Kp`, `Ki` | 1.0 N, 80 mA/N, 300 mA/N/s | Start values; changed from the viewer (or `F2.0`, `P80`, `I300` + Enter in the Serial Monitor) |
| `I_MIN_MA`, `I_MAX_MA` | 0, 800 mA | Range of the closing current (HLS3606M stall current is about 1.3 A) |
| `CURRENT_SIGN` | +1 | −1 if a positive current opens the finger |
| `K_ABD`, `I_ABD_MAX_MA` | 15 mA/deg, 300 mA | Sideways hold |
| `F_CONTACT_N`, `F_ABORT_N`, `FLEX_LIMIT_DEG`, `GRIP_TIMEOUT_MS` | 0.3 N, 8 N, 85°, 30 s | Contact detection and safety stops |
| `APPROACH_SPEED`, `APPROACH_LIMIT` | 1.5 rad/s, 80 (520 mA) | Approach |

**What it sends to the viewer** (every 12 ms, status every second):

| Data | Shown in the viewer |
|---|---|
| Sensors A and B (type 1) | Panels of sensors A and B |
| 2 servos (type 4) | [Servo graphs](#servo-graphs) |
| Grip (type 5): state, target, grip force, PI output, current commands of the two servos, flexion and sideways angle, Kp, Ki | [Grip panel](#grip-panel) (buttons, force and current graphs) |
| Status (type 2) | The line at the bottom |

**Record CSV** adds the servo and the grip columns (`grip_…`) ([CSV contents](#csv-contents)).
`python paxini_viewer.py --demo grip` runs it with a simulated finger and object.

Serial Monitor commands: `g` grip, `r` release, `F<N>` target, `P<val>` Kp, `I<val>` Ki, `c` zero, `s` status, `p` pause.

> Compiled and tried with the viewer's simulation only; **not tested with servos yet**. The gains are only a starting point.
> The current mode is switched by writing the servo's mode register, as in Feetech's examples. The sketch sets position mode again at start-up and on release.

#### Example 6: pinching with the index finger and thumb (pinch_control, HLS3606M)

[`pinch_control/pinch_control.ino`](pinch_control/pinch_control.ino) pinches an object between the index finger and the thumb
and controls the grip force with both fingertip sensors. It works like example 5, with these differences:

1. **Approach**: the index and the thumb close together (position mode, low current limit) towards the AmazingHand
   "Pinched" pose (index 80 / −80, thumb −10 / −80 on a right hand).
2. **Contact** on either sensor: the **thumb stops and holds that position** (position mode, current limit 1.3 A).
   The **index switches to current mode**.
3. **Grip force** = mean of the two sensors' force magnitudes, |F| = √(Fx² + Fy² + Fz²).
   PI control turns it into the index closing current, as in example 5. If the index touched first, it pushes the object on until it meets the thumb.
4. **Release**: both fingers open.

![Viewer with pinch_control (demo mode, simulated fingers)](images/pinch_control.png)

Settings at the top of the sketch (the others are as in example 5):

| Setting | Default | Meaning |
|---|---|---|
| `Side` | 1 | 1 right hand, 2 left hand (thumb pinch pose) |
| `IDX_1`, `IDX_2`, `THB_1`, `THB_2` | 1, 2, 7, 8 | Servo IDs of the index and the thumb |
| `IDX_MID_*`, `THB_MID_*` | 0 | Middle position offsets (degrees), as `MiddlePos` in `ah_demo` |
| `SENSOR_INDEX`, `SENSOR_THUMB` | 0 (A/J1), 1 (B/J2) | Which connector each fingertip sensor is on |
| `IDX_OPEN`, `IDX_PINCH`, `THB_OPEN`, `THB_PINCH_R`/`_L` | as `ah_demo` | Open and pinch poses (angles of the two servos) |
| `THUMB_HOLD_LIMIT` | 200 (1.3 A) | Thumb current limit while holding its position |

**What it sends to the viewer** (differences from example 5):

| Data | Shown in the viewer |
|---|---|
| 4 servos (type 4; index, then thumb) | [Servo graphs](#servo-graphs) for 4 servos |
| Grip (type 5) plus \|F\| of the index and the thumb and their fingertip and PIP axis positions (`FingerKinematics.h`, example 7) | In the [grip panel](#grip-panel): \|F\| of both fingers in the force graph, and the side view of the fingers |

**Record CSV** has the servo columns `S1_…` to `S4_…` and adds `grip_f_index_N`, `grip_f_thumb_N` and the fingertip positions.
`python paxini_viewer.py --demo pinch` shows it with simulated fingers.

> Compiled and tried with the viewer's simulation only; **not tested with servos yet**. Check `CURRENT_SIGN` first, as in example 5.
> Whether the thumb and the index tip meet well in the pinch pose depends on the real hand; adjust the poses if needed.

#### Example 7: fingertip position from the servo angles (fingertip_monitor)

[`handlib/finger_kinematics.py`](handlib/finger_kinematics.py) (Python) and
[`fingertip_monitor/FingerKinematics.h`](fingertip_monitor/FingerKinematics.h) (C++, for the Teensy) compute, from the two
servo angles of one finger, the fingertip position and the joint angles (MCP, PIP, sideways).

```python
from finger_kinematics import Finger
f = Finger()
r = f.forward(80, -80)       # servo angles in degrees from MiddlePos, as in the sketches
r["tip"], r["mcp"], r["pip"], r["abd"], r["at_stop"]
```
```cpp
#include "FingerKinematics.h"
FingerKinematics fk;
FingerPose p;
fk.forward(a1, a2, p);       // p.tip[0..2] mm, p.mcp, p.pip, p.abd deg, p.atStop
```

**Finger frame** (mm): origin at the gimbal centre (MCP), y along the straight finger, z towards the back of the hand
(the palm side is negative), x towards the first servo (ID 1, 3, 5, 7). This is the frame of the finger CAD parts.
The fingertip point is the centre of the Paxini GEN4 pad (0, 85, −7 on the straight finger); change `tip` / `tip0` for another point.
The result also has the PIP axis centre (`pip_point` / `pipPt`).

**Original AmazingHand.** The finger parts (Proximal, Distal, Link, Gimbal, rods) are the same in the original and the Enhanced hand.
Only the servo side differs (servo, horn and finger frame). `Finger.original()` (Python) / `fk.useOriginal()` (C++) switch to the
original's servo side: horn ball radius 5 mm, shafts at y −32.4, horn balls 10.85 mm below the gimbal, as in Pollen's MuJoCo model.

**Model.** Each horn ball (6 mm radius) pulls a 33 mm rod to a ball on the Link. The Link and the proximal segment
turn on the gimbal, and the four-bar linkage (see the [finger linkage viewer](#extra-finger-linkage-viewer)) couples the PIP to the MCP. The gimbal turns about the vertical
axis (sideways). For each pair of servo angles, the function finds the MCP and sideways angles at which both rods have
their length. Angles 0 / 0 (at `MiddlePos`) are the straight finger, as in the AmazingHand calibration.
If the servos ask for more opening than the finger's hyperextension stop (MCP −6°) allows, the result is the finger on
the stop (`at_stop`).

| Servo 1, 2 [deg] | MCP | PIP | Sideways | Fingertip x, y, z [mm] |
|---|---|---|---|---|
| 0, 0 | 0 | 0 | 0 | 0, 85, −7 |
| 30, −30 | 31 | 31 | 0 | 0, 54, −60 |
| 80, −80 | 68 | 64 | 0 | 0, −8, −68 |
| 20, 20 | 1 | 1 | −13 | 19, 83, −9 |
| −30, 30 | −6 (stop) | −6 | 0 | 0, 85, 5.5 |

**Accuracy.** The same method, applied to the original hand's dimensions, matches Pollen's MuJoCo model of the original
AmazingHand within 1.6 mm at the fingertip. The C++ version matches the Python version within 0.04 mm.
For the Enhanced hand, three dimensions come from the drawings and are **not yet checked on a real hand**:
the servo shafts at x ±6.05, y −32.0 (STS3032 drawing), the horn balls 9.9 mm below the gimbal, and the first servo on the +x side.

**Checking on the hand:** [`fingertip_monitor/fingertip_monitor.ino`](fingertip_monitor/fingertip_monitor.ino)
leaves the servos limp. Move the finger by hand: the Serial Monitor shows the servo angles, joint angles and fingertip
position 10 times a second (`t` = torque on/off). Set `ID_1`, `ID_2`, `MiddlePos_1`, `MiddlePos_2` and the servo type at the top.
The time of one calculation on the Teensy is printed too.
It sends nothing to the viewer (examples 6 and 8 show fingertip positions in the viewer).

### Moving the whole hand

Both use the same Teensy sketch, `hand_firmware` ([with or without ROS 2](#using-the-whole-hand-from-the-pc-with-or-without-ros-2)).

#### Example 8: the whole hand from a PC program (hand_firmware, without ROS 2)

[`hand_firmware/hand_firmware.ino`](hand_firmware/hand_firmware.ino) is a general sketch for PC programs. Every 12 ms it
reads all 8 servos and the sensors (up to 4) and streams them (the [Stream format (Teensy → PC)](#stream-format-teensy--pc)). It takes commands from the PC:
- servo targets (degrees from MiddlePos, speed in °/s)
- torque on/off per servo
- grip: one finger (the index on an object) or pinch (index and thumb, as in example 6), with target force and PI gains
- release
- sensor zeroing

The grip works as in examples 5 and 6 and needs **HLS3606M** servos; with STS3032 the grip command is refused and
position control works as usual. While a grip runs, position commands to the gripping servos are ignored.
**The servos start with the torque off**; the PC switches it on.

Settings at the top of the sketch: servo type (example 2), `SERVO_ID[8]` (1–8: index 1–2, middle 3–4, ring 5–6, thumb 7–8),
`MiddlePos[8]`, `Side`, `SENSOR_GEN` (generation per connector A–D, as in example 1; default A, B = GEN4, C, D = 0),
`SENSOR_INDEX` / `SENSOR_THUMB` (the sensors the grip uses: 0 = A/J1, 1 = B/J2), and the grip settings of example 5.
In the Serial Monitor the single letters of the other sketches still work (`g` pinch, `r`, `F2.0`, `P80`, `I300`, `c`, `s`).

**PC side: [`handlib/`](handlib/)** (Python, no ROS; pyserial + numpy):

| File | Contents |
|---|---|
| `hand_protocol.py` | Frames, decoders, command encoders, `SerialLink` (USB, reconnects after an upload or unplug), `HandClient` |
| `hand_sim.py` | Simulated sketches (`FakeHand` = hand_firmware) for tests without hardware |
| `finger_kinematics.py` | Fingertip position from the servo angles (example 7) |
| `hand_model.py` | Position and direction of the four fingertips in the wrist frame ([3D hand](#3d-hand-wrist-frame)) |
| `test_hand_protocol.py` | Tests: `python test_hand_protocol.py` |

[`examples/hand_simple.py`](examples/hand_simple.py) is the smallest program: torque on, move two fingers, pinch at 1 N and
2 N, release, printing the state twice a second.

```powershell
pip install pyserial numpy
python software/examples/hand_simple.py --port COM5    # or --fake without hardware
```
```python
from hand_protocol import HandClient, GRIP_PINCH
hand = HandClient("COM5").start()          # None = find the Teensy, "fake" = simulated hand
hand.torque([True] * 8)
hand.move([30, -30, None, None, None, None, None, None], speed_dps=200)   # degrees from MiddlePos
hand.start_grip(GRIP_PINCH, 1.0)            # target 1 N (HLS3606M)
hand.servos, hand.sensors, hand.grip        # latest data
hand.release(); hand.close()
```

**What it sends to the viewer** (every 12 ms, status every second):

| Data | Shown in the viewer |
|---|---|
| Sensors (type 6): the resultant of every sensor set in `SENSOR_GEN` (up to 4, GEN4 and GEN3 may be mixed); taxels of 2 sensors per cycle, in turn | One panel per sensor in use |
| 8 servos (type 4) | [Servo graphs](#servo-graphs) for 8 servos |
| Grip (type 5): the same as example 6, plus the grip mode | [Grip panel](#grip-panel) and the side view of the fingers |
| Status (type 2) | The line at the bottom |

Your program (`HandClient`) and the viewer cannot open the same USB port at the same time: use one of them, or use ROS 2
(example 9). `python paxini_viewer.py --demo hand` runs it with the simulated hand.

> Compiled and tried with the simulated hand only; **not tested on the real board yet**.

#### Example 9: the whole hand from ROS 2 (hand_firmware, ros2)

```
Teensy (hand_firmware) --USB, the stream format--> hand_bridge node --ROS 2 topics / services--> other nodes, viewer, RViz, rosbag2
```

ROS 2 is used only between the PC programs: the Teensy keeps the USB protocol, and the `hand_bridge` node is the only
program that opens the USB port. Any number of nodes (the viewer, RViz, PlotJuggler, your controllers) can use the data at
the same time. Tested with ROS 2 Jazzy on Ubuntu 24.04 in WSL2 with the simulated hand.

##### Setup
- Ubuntu 24.04 with ROS 2 Jazzy (native, or WSL2 on Windows).
- On Windows, pass the Teensy's USB to WSL2 with [usbipd-win](https://github.com/dorssel/usbipd-win) (PowerShell as administrator):
  ```powershell
  usbipd list                          # find the Teensy's BUSID
  usbipd bind --busid 2-3              # once
  usbipd attach --wsl --busid 2-3      # after each plug-in; it appears as /dev/ttyACM0 in WSL
  ```
  In Ubuntu, add yourself to the `dialout` group to open `/dev/ttyACM0`: `sudo usermod -aG dialout $USER` (log in again).
- Build (the packages use `software/handlib`, so build from the cloned repository):
  ```bash
  mkdir -p ~/eh_ws/src && cd ~/eh_ws/src
  git clone https://github.com/m-va/EnchantingHand
  cd ~/eh_ws && source /opt/ros/jazzy/setup.bash && colcon build
  source install/setup.bash
  ```

##### Running
```bash
ros2 launch enchanting_hand hand.launch.py                 # finds the Teensy (or port:=/dev/ttyACM0)
ros2 launch enchanting_hand hand.launch.py fake:=true      # simulated hand, no hardware
```
Set `middle_pos` in `ros2/enchanting_hand/config/hand.yaml` to the same values as `MiddlePos` in the sketch.

| Name | Type | Contents |
|---|---|---|
| `/hand/joint_states` | `sensor_msgs/JointState` | 8 servos `index_1` … `thumb_2`: angle from MiddlePos [rad], speed [rad/s], effort = motor current [A] |
| `/hand/<sensor>/wrench` | `geometry_msgs/WrenchStamped` | Resultant force of each sensor in use [N]. `<sensor>` = `sensor_names` in `hand.yaml`: `index` (A), `thumb` (B), `middle` (C), `ring` (D). frame_id `<sensor>_tip` (whether the sensor axes match the fingertip frame is not checked yet) |
| `/hand/<sensor>/taxels` | `enchanting_hand_msgs/Taxels` | Raw taxel values (85 on GEN4, 52 on GEN3) |
| `/hand/grip_state` | `enchanting_hand_msgs/GripState` | State, mode, target, grip force, \|F\| of both sensors, current, gains |
| `/diagnostics` | `diagnostic_msgs/DiagnosticArray` | Input voltage, USB-C PD, sensor error counters (1 Hz) |
| `/tf` | | `<finger>_tip` (fingertip position and orientation) and `<finger>_pip` in the wrist frame `hand_wrist`; `<finger>` = `index`, `middle`, `ring`, `thumb` ([3D hand](#3d-hand-wrist-frame)) |
| `/tf_static` | | `<finger>_base` (finger base = MCP, the finger frame of example 7) in `hand_wrist` |
| `/hand/joint_commands` (subscribed) | `trajectory_msgs/JointTrajectory` | Last point: positions [rad from MiddlePos], velocities [rad/s] (optional) |
| `/hand/grip` (service) | `enchanting_hand_msgs/Grip` | Start a grip (mode, target N, Kp, Ki; 0 = unchanged) or change it while gripping |
| `/hand/release`, `/hand/recalibrate` | `std_srvs/Trigger` | Release; zero the sensors (only while idle) |
| `/hand/torque` | `std_srvs/SetBool` | Torque on/off for all 8 servos |

```bash
ros2 service call /hand/torque std_srvs/srv/SetBool "{data: true}"
ros2 topic pub --once /hand/joint_commands trajectory_msgs/msg/JointTrajectory \
  "{joint_names: [middle_1, middle_2], points: [{positions: [0.5, -0.5]}]}"
ros2 service call /hand/grip enchanting_hand_msgs/srv/Grip "{mode: 1, target: 1.5, kp: 0.0, ki: 0.0}"
ros2 service call /hand/release std_srvs/srv/Trigger
ros2 bag record /hand/joint_states /hand/index/wrench /hand/thumb/wrench /hand/grip_state /tf /tf_static    # recording
```

**What it sends to the viewer:** the Teensy sends the same data as in example 8, and the `hand_bridge` node turns it into
topics. With `--ros` the viewer reads those topics and shows the same screens as in example 8 ([With ROS 2](#with-ros-2)).
Servo goal, load, voltage and temperature are not in the ROS 2 topics and stay empty in this mode.

> Built and tried with the simulated hand (`fake:=true`); **not tested with the real board yet**.

---

[← Top page](../README.md)
