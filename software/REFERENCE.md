English | [日本語](REFERENCE.ja.md) · [← Software](README.md)

# Software reference

Background for writing your own sketches and PC programs. How to use the examples is in the [Software guide](README.md).

- [Stream format](#stream-format)
- [Sensor communication](#sensor-communication)
- [Servo differences and the board's servo bus](#servo-differences-and-the-boards-servo-bus)
- [Fingertip position](#fingertip-position)
- [Extra: finger linkage viewer](#extra-finger-linkage-viewer)

## Stream format

For writing your own program. After receiving `B`, the Teensy sends these frames:

```
0xA5 0x5A | type (1 byte) | len (2 bytes, little endian) | payload (len bytes) | CRC8
```

CRC8 covers type through the end of payload and uses the same method as the sensor (initial value 0xFF, table lookup).

| type | Period | payload |
|---|---|---|
| 6 data | 12 ms (`paxini_test`, `hand_firmware`) | `seq` u32, `t_us` u32, number of sensors u8 (4), then for sensors A, B, C, D in order: generation u8 (4, 3, 0 = not used), `flags` u8 (bit0 resultant OK, bit1 taxels OK), Fx Fy Fz int16 (0.05 N/LSB), one (Fx int8, Fy int8, Fz uint8) per taxel (85 on GEN4, 52 on GEN3, none for 0). 1061 bytes with 4 GEN4 |
| 1 data | 12 ms (`finger_monitor`, `grip_control`, `pinch_control`) | older form for sensors A and B of one generation: `seq` u32, `t_us` u32, then per sensor the same as type 6 without the generation byte. 532 bytes (GEN4) / 334 bytes (GEN3) |
| 2 status | 1 s | input voltage mV u16, PD_PG u8, then ok, crc_err, no_response (u32) for each sensor (A–D; A and B for type 1 sketches; none for `ah_demo`) |
| 3 text | as needed | ASCII message (e.g. recalibration done) |
| 4 servo | 12 ms, before each data frame; `ah_demo` sends no data frames (`ah_demo` and `hand_firmware` 8 servos, `pinch_control` 4, `finger_monitor` and `grip_control` 2) | `seq` u32 (same as the data frame that follows), `t_us` u32, phase u8 (0 stop, 1 close, 2 open, 3 torque off, 4 demo; the grip state in the grip examples), number of servos u8, then per servo 14 bytes: ID u8, flags u8 (bit0 read OK, bit1 torque on, bit2 goal valid), goal, position (2048 = centre, 4096 per turn for every servo type), speed (steps/s), load (0.1 %), current (raw) as int16, voltage u8 (0.1 V), temperature u8 (°C) |
| 5 grip | 12 ms, between the servo and the data frame (`grip_control`, `pinch_control`) | `seq` u32, `t_us` u32, state u8 (0 idle, 1 approach, 2 grip, 3 release), then int16: target, force (0.01 N), PI output, current command of servo 1 and 2 (mA), flexion, sideways angle (0.1°), Kp (0.1 mA/N), Ki (0.1 mA/N/s); `pinch_control` adds \|F\| of the index and the thumb (0.01 N), then fingertip x y z of the index and the thumb and PIP axis centre x y z of both (0.1 mm, each in its own finger frame, example 6; −32768 = none) |

`hand_firmware` (example 7) adds the grip mode (0 one finger, 1 pinch) as the last
int16 of type 5. It also takes these frames **from the PC** (same framing; encoders in `handlib/hand_protocol.py`):

| type | payload |
|---|---|
| 0x10 servo targets | mask u8 (bit k = servo k+1), then for servos 1–8: target int16 (0.1° from MiddlePos), speed u16 (°/s, 0 = maximum) |
| 0x11 torque | mask u8, on-bits u8 |
| 0x12 grip | mode u8 (0 one finger, 1 pinch), target int16 (0.01 N), Kp u16 (0.1 mA/N), Ki u16 (0.1 mA/N/s); 0xFFFF = unchanged. While gripping it changes the target / gains |
| 0x13 release | none |
| 0x14 recalibrate | none (only while idle) |

## Sensor communication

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

### Mixing GEN4 and GEN3, up to 4 sensors

The GEN4 and GEN3 use the same connector and pin order, SPI mode, select addresses and read / write commands; only the
resultant force (address and format) and the number of taxels differ. So they can share the SPI bus: every sensor gets
SCK, MOSI and MISO, and its own three CS lines; only the selected sensor drives MISO.
[`Paxini.h`](sample1_paxini_test/Paxini.h) (used by `paxini_test` and `hand_firmware`) keeps the generation per sensor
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
- The sketches of examples 5, 8 and 9 read sensors A and B of one generation (`PAXINI_GEN`).
- The GEN3 side follows the GEN3 manual and has not been tried on hardware.

## Servo differences and the board's servo bus

[`BoardServo.h`](sample4_ah_demo/BoardServo.h), included in every example with servos, handles these differences:

| | SCS0009 | STS3032 | HLS3606M |
|---|---|---|---|
| Library class (FTServo) | `SCSCL` | `SMS_STS` | `HLSCL` |
| Position | 1024 steps over 300°, centre 511 | 4096 steps over 360°, centre 2048 | same as STS3032 |
| Speed unit | 1 step/s | 1 step/s | 50 steps/s (0.732 rpm) |
| Current control | no | no | constant-current mode (6.5 mA per unit) |
| Current reading | unit not checked | ×6.5 mA (assumed) | ×6.5 mA (Feetech example) |

Every position command to the HLS3606M also carries the current limit `HLS_CURRENT_LIMIT` = 200 (1.3 A).
Use the HLS3606M in position mode (mode 0, the factory setting). If you have tried the current mode (`EleMode()`), set it back with `ServoMode(id)`.

**Why the AmazingHand Arduino examples need changes.** The board's servo bus sends and receives on one wire:

- The Teensy's TX (pin 1) reaches the bus only while pin 2 is high. `Serial1.transmitterEnable(2)` does this automatically.
  Without it, the servos do not move.
- The RX side (pin 0) always listens to the bus, so every byte the Teensy sends comes back to it. `BoardServo.h` removes this echo.

**To drive the servos from your own sketch**, copy `BoardServo.h` into its folder.

```cpp
// #define SERVO_HLS3606M
// #define SERVO_SCS0009
#include "BoardServo.h"
BoardServo sc;

void setup() {
  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);   // required on this board
  sc.pSerial = &Serial1;
}
```

`MoveTo()` and `SyncMoveTo()` take positions in the servo's steps (`servoPos()` converts from degrees) and speeds in steps/s
(`servoSpeed()` converts from rad/s). `Update(id)` reads the servo's state; then `ReadPos(-1)`, `ReadLoad(-1)` and so on return
the values. The other FTServo functions can be used as they are.

## Fingertip position

How `FingerKinematics.h` (C++) of example 6 and `handlib/finger_kinematics.py` (Python) work.

**Finger frame** (mm): origin at the gimbal centre (MCP), y along the straight finger, z towards the back of the hand,
x towards the first servo (ID 1, 3, 5, 7). The fingertip point is the centre of the Paxini GEN4 pad (0, 85, −7 on the
straight finger); change `tip` / `tip0` for another point.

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

## Extra: finger linkage viewer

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
.venv\Scripts\python -m pip install -r requirements.txt
.venv\Scripts\python linkage_viewer.py                          # open a window
.venv\Scripts\python linkage_viewer.py --rod -4                 # start at a rod travel of -4 mm
.venv\Scripts\python linkage_viewer.py --phi 45 --png out.png   # save the MCP 45° view as an image
```

---

[← Software](README.md)
