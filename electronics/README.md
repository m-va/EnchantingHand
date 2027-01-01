English | [日本語](README.ja.md) · [← Top page](../README.md)

# Electronics: palm board (Hardware guide)

We developed a palm board that connects **8 servos and up to 4 Paxini tactile sensors to a Teensy 4.0** and fits inside the palm of both AmazingHand Enhanced and the original AmazingHand.
The hand needs no external controller: just a USB-C charger for power and a USB cable to the PC.

- **The tactile sensors just plug in.** The Paxini sensor uses a tiny DF53 connector (0.6 mm pitch) that is very hard to solder by hand. All four connectors are already mounted on the board, so you only plug in the sensor cables.
- **Powered over USB-C.** A USB-C PD charger or power bank with 9 V output is enough. The board makes 6 V for the servos and 5 V for the Teensy and the sensors.
- **Room for 4 sensors.** Two sensors (index finger and thumb) plug into J1/J2 on the top. Two more connectors, J15/J16 on the bottom, are there for adding sensors later. The software in this repository reads two sensors (A and B).
- **8 servos on one bus.** Eight servo connectors, all on one bus driven by the Teensy. For the STS3032 (Enhanced) and the SCS0009 (original).
- **Fits inside the hand.** About 53 × 51.5 mm. It sits under the back cover (Top_Shell), and the USB ports are reachable from the back of the hand. It is screwed down at the same three points in both hands (the two bottom corners in the board pictures, and the slot at the top).
- **One Teensy does everything.** The Teensy 4.0 (600 MHz) reads two sensors at their full rate (83.3 Hz), drives the servos, and talks to the PC over USB.

The design is open (KiCad project, Gerbers, JLCPCB data), so you can order the board yourself. Ready-made boards are also planned.

This page has two parts:

- **[About the board](#about-the-board)**: board images, circuit, Teensy pin usage
- **[Build steps](#build-steps)**: what you need → ordering → power check → soldering → assembly

For building AmazingHand itself, follow the official guide ([Enhanced](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced), [original](https://github.com/pollen-robotics/AmazingHand)).

## About the board

<table>
<tr>
<td width="50%"><img src="images/palm_top.png" alt="Palm board (top)"></td>
<td width="50%"><img src="images/palm_bottom.png" alt="Palm board (bottom)"></td>
</tr>
<tr valign="top">
<td>Top: Teensy 4.0 (outline), sensor connectors J1/J2 (DF53), USB-C (J12)</td>
<td>Bottom: 8 servo connectors J3–J10 (SPOX), sensor connectors J15/J16 (DF53, for sensors C and D), 5 V regulator</td>
</tr>
</table>

### Testing status

This board (v0.7) has been tested on real hardware with one tactile sensor at a time, on J1 and on J2. Two sensors at the same time do not read correctly yet; this is being investigated. J15/J16 and the servos have not been tested on this board (the servos were tested on the [old board v0.5](v0.5/README.md)). On your first board, always do the [first power check](#3-first-power-check).

### Circuit

Schematic: [images/palm_schematic.pdf](images/palm_schematic.pdf)

| Function | Details |
|---|---|
| Power input | USB-C PD (CH224A requests 9 V) |
| Servo power | Buck TPS565208 → **+6 V** (STS3032 and SCS0009 both rated 4.8–6 V). Below 7.2 V input it cannot reach 6 V |
| Logic power | +6 V → LDO → **+5 V** (Teensy VIN and sensors) |
| Power LEDs | D1 green = +5V, D2 red = +6V (about 2 mA each) |
| Servos | J3–J10, all 8 on one bus (half-duplex 1 Mbps). Any servo can go in any connector; servos are told apart by ID. Pins: 1 GND, 2 +6 V, 3 DATA |
| Tactile sensors | J1 = sensor A, J2 = sensor B (DF53-8S-0.6H). The pin order is the reverse of the sensor's (1 SCLK, 2 GND, 3 MOSI, 4 VDD, 5 MISO, 6 CS1, 7 CS2, 8 CS3), because the cable swaps pin 1 and pin 8. J15 = sensor C, J16 = sensor D (bottom side, same pin order). All four on SPI0; CS on pins 3/4/5 for A, 6/7/8 for B, 9/10/20 for C, 21/22/23 for D (each CS pulled up to 3.3 V with 10 kΩ) |
| Other | J13 = UART4 (Teensy pins 17/16), J14 = pad for a PROG button. Pin 14 = input voltage (VIN_RAW × 10/57), pin 15 = PD good (low = OK) |

### Teensy pin usage

| Pin | Use |
|---|---|
| 0 / 1 / 2 | Servo bus RX / TX / direction (Serial1) |
| 3, 4, 5 | Sensor A CS1, CS2, CS3 |
| 6, 7, 8 | Sensor B CS1, CS2, CS3 |
| 9, 10, 20 | Sensor C CS1, CS2, CS3 (J15) |
| 11 / 12 / 13 | SPI MOSI / MISO / SCK (SCK through 51 Ω) |
| 14 | Input voltage measurement |
| 15 | PD good (low = OK) |
| 16 / 17 | UART4 RX / TX (J13) |
| 18 / 19 | Free (I2C SDA / SCL) |
| 21, 22, 23 | Sensor D CS1, CS2, CS3 (J16) |

### Sensor output rate

Paxini's website reads as if the PX6AX series can output at 1000 Hz. However, the GEN4 user manual (V1.0.5) supplied with the product gives the output rate of the DP-S2015-Elite as **83.3 Hz** (the GEN3 manual says the same).
When asked (November 2026), Paxini replied:
- 1000 Hz is a **custom specification**, not available on the standard product.
- At 1000 Hz, only the **resultant force** is returned (no taxel distribution).
- High-speed operation produces more heat and lowers accuracy.

Plan on 83.3 Hz for the standard product. The PC viewer in this repository also receives at a 12 ms period (about 83 frames/s).

With four sensors, all of them share one SPI bus. At 1 MHz, reading every taxel of one sensor takes about 2.4 ms, so four sensors take about 9.5 ms of the 12 ms period. Reading only the resultant forces takes about 0.25 ms per sensor.

### Files in this folder

| Path | Contents |
|---|---|
| [`palm/`](palm/) | KiCad 10 project of the palm board (4 layers, 1.6 mm, about 53 × 51.5 mm), routed. `palm.pretty/` has the custom footprints (Teensy 4.0 THT, Hirose DF53-8S-0.6H, slot) |
| [`palm/fab/`](palm/fab/) | Manufacturing data: Gerbers, JLCPCB BOM / CPL, list of hand-soldered parts |
| [`images/`](images/) | Board renders and the schematic PDF |
| [`v0.5/`](v0.5/README.md) | Manual and schematic of the old board v0.5 (servo control only) |

## Build steps

### 1. What you need

Stores and prices are in the [bill of materials (BOM)](../BOM.md).

#### Board and electronics

| Part | Qty | Notes |
|---|---|---|
| Palm board | 1 | Order from JLCPCB with assembly ([2.](#2-ordering-the-board-jlcpcb)) |
| Teensy 4.0 | 1 | A version without pin headers is fine |
| 2.54 mm pin header (1 × 14) | 2 | |
| Paxini PX6AX DP-S2015-Elite (GEN4 or GEN3) | 2 | Fingertip tactile sensors (the board takes up to 4) |
| DF53 cable (8 pin, supplied) | 2 | Supplied with the sensor (about 130 mm). Too short to reach the board, so it is lengthened ([6.](#extending-the-sensor-cables-splicing)) |
| Wire for the extension, about AWG30 stranded; heat-shrink tubing Ø1.5 / Ø5 mm | as needed | Splicing the sensor cables (8 wires × about 10 cm × 2) |
| Servos: Feetech STS3032 (Enhanced) or SCS0009 (original) | 8 | AmazingHand servos with 3-pin cables (Molex 5264 on the STS3032; the SCS0009 plugs straight in too) |
| Power | 1 | USB-C PD charger or power bank (with **9 V output**) |
| 1.27 mm pin header | optional | J13 (UART4), J14 (PROG button) |
| Multimeter | 1 | For the power check |

#### Screws

The board is fixed at the same three points in Enhanced and in the original hand. The only new screw is the one for the slot.

- **Bottom left and right holes** (the bottom corners in the board pictures): clamped by the original screws that hold the Top_Shell, through the board's ears.
- **Top slot** (above sensor connector J1): replace the wrist-side screw of the middle finger's Finger_Frame (self-tapping 2.5 × 8) with a **2.5 × 10** and clamp the board with it. The screw sits at the right end of the slot on Enhanced and at the left end on the original.

#### Printed parts

Palm parts are replaced to hold the board, four on Enhanced and three on the original (there is a set for [Enhanced](../mechanical/palm/enhanced/) and one for the [original](../mechanical/palm/original/)), and the fingers get slim ones that can hold the sensor (all four on Enhanced, the index finger and thumb on the original). See [Mechanical](../mechanical/FIXED_THUMB.md).

### 2. Ordering the board (JLCPCB)

The files are in [`palm/fab/`](palm/fab/).

| File | Use |
|---|---|
| `palm_gerbers.zip` | Board data (4-layer Gerbers + drill) |
| `palm_bom_jlc.csv` | Bill of materials (with LCSC part numbers) |
| `palm_cpl_jlc.csv` | Part positions and rotations |
| `palm_hand_solder.csv` | Parts you solder yourself |

#### PCB

1. Log in at [jlcpcb.com](https://jlcpcb.com/) and open **Order now**.
2. Upload `palm_gerbers.zip`. The size and layer count are read from it.
3. Check the following. Everything else can stay at the defaults.

| Option | Setting | Why |
|---|---|---|
| Layers | **4** | Inner 1 = GND, inner 2 = +6 V |
| PCB Thickness | **1.6 mm** | The printed parts assume this thickness |
| Surface Finish | ENIG recommended | Better soldering of the 0.6 mm pitch DF53 and the USB-C |

#### PCB Assembly

1. Turn on **PCB Assembly** lower on the same page and set:

| Option | Setting |
|---|---|
| PCBA Type | **Standard** (there are parts on the bottom side) |
| Assembly Side | **Both Sides** |
| Confirm Parts Placement | Yes recommended |

2. Click **Next** and upload `palm_bom_jlc.csv` and `palm_cpl_jlc.csv`.
3. Check that every line is Matched and in stock. Replace out-of-stock parts with ones of the same value and package.
4. **J1/J2/J15/J16 (DF53, 0.6 mm pitch)** are hard to solder by hand, so have them assembled.
5. **J3–J10 (servo SPOX, through-hole)** cost extra to assemble. You may leave them out and solder them yourself (Molex 22-03-5035, LCSC C293315).
6. In the placement preview, check the pin-1 orientation of ICs, transistors, and connectors, especially U2–U5, U8, J1/J2/J15/J16, and J12 (USB-C). For the SPOX, check that the model's pins sit on the pads. Check that J1/J2 both face the same way, with their openings towards the cable hole. J15/J16 are on the bottom, with their openings towards the board edge on the index finger and thumb side.

### 3. First power check

When the board arrives, check that the power circuit works **before mounting the Teensy**.
With no Teensy, sensors, or servos fitted, connect a PD charger or power bank to USB-C and measure with a multimeter.

<img src="images/power_check.png" alt="Where to measure in the power check" width="600">

| Rail | Where | Expected |
|---|---|---|
| VIN_RAW | C18 pad | about 9 V |
| +6V | Servo connector pin 2 (middle) | about 6.0 V |
| +5V | Teensy VIN hole | about 5.0 V |
| GND | Teensy GND hole (square pad) | |

Both LEDs, green (D1) and red (D2), should be on now. If only the red one is off, the input is below 7.2 V or the 6 V supply is not running.

If a value is wrong, disconnect power immediately and check part orientation and solder joints.

### 4. Soldering

Do this after the power check in 3. gives the right values.

1. **Cut VIN–VUSB on the Teensy.** Cut the thin trace joining VIN and VUSB on the bottom of the Teensy with a knife and confirm with a multimeter that they are no longer connected (see the bottom view on [PJRC's Teensy 4.0 page](https://www.pjrc.com/store/teensy40.html)).
   - If you don't, the PC's USB 5 V fights the board's 5 V.
   - After cutting, **neither the Teensy nor the sensors run from micro-USB alone**. Always power the board from USB-C (PD 9 V).
2. Mount the Teensy on 2.54 mm pin headers. Keep the headers' black plastic (2.5 mm thick) between the Teensy and the board: this gap clears the parts under the Teensy (U5 and others, up to 1.75 mm tall).
   - **Orientation**: parts side up, with the micro-USB connector facing the same way as the USB-C (J12).

   <img src="images/teensy_orientation.png" alt="Teensy orientation" width="600">
3. Optionally fit 1.27 mm headers to J13 (UART4) and J14 (PROG). Wire pin 1 of J14 to the PROGRAM pad on the bottom of the Teensy; with an external button you can enter programming mode without opening the case.

### 5. Reading the sensors

Before the board goes into the hand, you can try it with just the board, the Teensy and the tactile sensors. After [setting up](../software/README.md#setting-up) as in the [Software guide](../software/README.md), check with examples 1 and 2 that the sensors can be read.

| Software | What it does |
|---|---|
| [Example 1](../software/README.md#example-1-tactile-sensors-as-text) | Upload the sketch and watch the sensor values in the Serial Monitor |
| [Example 2](../software/README.md#example-2-tactile-sensors-in-the-viewer) | Keep the same sketch, connect the PC viewer and see the force at each taxel and the resultant force |

The examples with servos can be tried as soon as one finger is built ([6.](#testing-with-one-finger)).

### 6. Assembly

#### Testing with one finger

Once one index finger is built (servo IDs 1 and 2, see [setting the IDs](../software/README.md#servo-preparation-set-the-ids)), run it before it goes into the hand. Leave the board on the desk and plug the two servos into the servo connectors (J3–J10) on the bottom of the board. All 8 are on one bus, so any connector works.
These examples in the Software guide need only these two servos:

| Example | What it does |
|---|---|
| [Example 3](../software/README.md#example-3-move-one-finger) | One finger on the Teensy alone (`ah_finger_test`). Start here |
| [Example 4, way B](../software/README.md#b-the-amazinghand-python-examples-servo_bridge) | The AmazingHand Python examples from the PC (FingerTest) |
| [Example 5](../software/README.md#example-5-sensors-and-servos) | Finger test with sensor and servo graphs |
| [Example 8](../software/README.md#example-8-hold-a-grip-force-hls3606m) | Grip-force control with the tactile sensor (HLS3606M only) |
| [Example 6](../software/README.md#example-6-compute-the-fingertip-position) | Fingertip position from the servo angles |

With the sensor on the fingertip, the cable is not lengthened yet, so keep the board right next to the base of the finger.

#### Assembling the whole hand

1. Build AmazingHand following the official guide, but use the STLs from this repository (Enhanced or original set) for Hand_Plate, Top_Shell, and Wrist_Interface. On Enhanced, the Palm_Shell and the finger bases are replaced too and the order is different, so read the [mechanical page](../mechanical/FIXED_THUMB.md#for-amazinghand-enhanced-palmenhanced) first.
2. **Lay the servo cables in the grooves.** Route each cable from the wrist end of its servo down through the gap at the wrist end of the servo into the groove on top of the Hand_Plate. It passes under the top edge of the board and comes out into the space on the palm side.
   - The connectors do not have to go through any hole. Just drop the cables into the grooves from above before fitting the board.
   - The cable of the middle finger's left servo goes sideways through the gap at the wrist end of the servos and joins the right-hand groove.
3. Plug the servo connectors into the servo connectors (J3–J10, any of them) on the bottom of the board.
4. Pass the sensor cables through the board's cable hole (10 × 3.8 mm) and plug them into DF53 J1 (sensor A) and J2 (sensor B). The supplied cables are short, so lengthen them first (see below).
   - Sensors C and D (if used) go into J15/J16 on the bottom of the board. Plug them in before fitting the board, like the servo connectors; they do not go through the cable hole.
5. Place the board on the Hand_Plate (at the height of the top of the Wrist_Interface) and clamp the top slot with the middle finger frame's wrist-side screw (2.5 × 10). The screw sits at the right end of the slot on Enhanced and at the left end on the original.
6. Fit the Top_Shell and fasten it with its original screws, clamping the board's two bottom ears. The Teensy micro-USB and the USB-C are reachable through the cut-outs on the wrist side of the Top_Shell.

#### Extending the sensor cables (splicing)

The DF53 cable supplied with the sensor is **about 130 mm**, which does not reach from the fingertip to the palm board.
So the cable is cut and lengthened with thin wire.

You need: 8 pieces of thin stranded wire, about AWG30, 10 cm each (different colors help), heat-shrink tubing Ø1.5 mm (for 16 joints) and Ø5 mm (about 4 cm, over the whole splice).

1. Build the finger first, lay the cable in the finger's grooves, fit the covers, and bring it out to the palm side past the outer end of the MCP axle (see [Mechanical](../mechanical/FIXED_THUMB.md)).
2. Cut the cable leaving about 30 mm on the board-side plug. About 100 mm stays on the sensor side, so the splice sits around the base of the finger (on the palm side of the MCP joint). Never put the splice inside a finger joint.
3. Find the length to add by laying the cable to the board and measuring.
4. Splice each wire to the same wire of the other piece (do not swap any). The cable connects pin 1 at one end to pin 8 at the other; J1/J2/J15/J16 are made for that.
   - Strip about 3 mm, tin both ends, and solder them overlapped.
   - Put a Ø1.5 mm heat-shrink tube over each joint.
5. Put the Ø5 mm heat-shrink tube over the whole splice.
6. Tape the splice lightly in a place on the palm side that does not move with the finger.

SPI runs at 1 MHz, so 20–25 cm in total should be fine. Lightly twisting the SCLK wire with a GND wire adds margin.

### 7. Next step

The remaining examples (`ah_demo` of example 4, examples 7, 9 and 10) use the whole hand. Try them in the [Software guide](../software/README.md).

---

[← Top page](../README.md)
