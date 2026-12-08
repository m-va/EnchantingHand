English | [日本語](README.ja.md)

# EnchantingHand

A modification kit for [AmazingHand](https://github.com/pollen-robotics/AmazingHand) (Pollen Robotics; both [Enhanced](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced) and the original)
that puts a **Teensy 4.0 control board** in the palm and adds **Paxini PX6AX GEN4 tactile sensors** (DP-S2015-Elite) to the fingertips.

The project is developed in three parts: **electronics** (the palm board that drives the servos and reads the sensors),
**software** (programs for the Teensy and the PC), and **mechanical** (3D-printed parts that hold the board and the sensors).

<table>
<tr>
<th width="33%">1. <a href="electronics/README.md">Electronics</a></th>
<th width="33%">2. <a href="software/README.md">Software</a></th>
<th width="33%">3. <a href="mechanical/README.md">Mechanical</a></th>
</tr>
<tr>
<td align="center"><a href="electronics/README.md"><img src="electronics/images/palm_top.png" alt="Palm board" height="180"></a></td>
<td align="center"><a href="software/README.md"><img src="software/images/paxini_viewer.png" alt="PC viewer" height="180"></a></td>
<td align="center"><a href="mechanical/README.md"><img src="mechanical/images/finger_overview.png" alt="Slim finger with a tactile fingertip" height="180"></a></td>
</tr>
<tr valign="top">
<td>Palm board with a Teensy 4.0, connectors for 8 servos and up to 4 tactile sensors, and USB-C PD power. KiCad project, Gerbers and JLCPCB data, circuit and Teensy pins, ordering, soldering, installation (Hardware guide).</td>
<td>Teensy sketch that reads the two tactile sensors, and a PC viewer for the taxel maps and forces. Running the AmazingHand servo examples from the PC or on the Teensy alone. Extra: finger linkage viewer (Software guide).</td>
<td>Palm parts modified to hold the board (for Enhanced and for the original), and a slim finger whose tip holds the tactile sensor, for the index finger and thumb.</td>
</tr>
</table>

To build: make the board (1), check the sensors (2), and print the parts (3) for assembly.

> **Status (2026-11)**
> - Works with both **AmazingHand Enhanced (STS3032 servos)** and the **original AmazingHand (SCS0009 servos)**. The board is the same; the printed palm parts differ.
>   On both hands the board is held at three points (the two bottom corners in the board pictures and the slot at the top) ([Mechanical](mechanical/README.md#for-the-original-amazinghand-palmoriginal)).
> - The board has **not been tested on real hardware yet** (hardware tests were done only on an earlier version of the board). Fitting it to the original has been checked in CAD only.
> - The slim finger with the sensor fingertip has **not been printed or tested yet** (checked in CAD only).
> - Of the examples with servos ([Software](software/README.md), examples 2–9), example 2 (one finger) has been tested on real hardware with SCS0009 servos. The others compile but have not been tested yet.

## Replacing the servos with the HLS3606M (Enhanced)

On Enhanced, the STS3032 servos can be replaced with the Feetech **HLS3606M**.

- It has **the same dimensions as the STS3032**, so the finger and palm parts are used as they are.
- It has **more torque** than the STS3032.
- Besides position, it takes **a motor current (= torque) command**.
- It **costs more**: about $38 per servo against about $30 for the STS3032, so about $65 more for 8 ([BOM](BOM.md#with-hls3606m-servos)).

The software supports both servos. To build a Teensy sketch for the HLS3606M, remove the `//` in front of `// #define SERVO_HLS3606M` at the top. The sketches take care of the differences between the two servos, such as the speed unit and the current limit ([Software](software/README.md#servo-differences-and-the-boards-servo-bus)).
With the current command, the force measured by the fingertip sensors can be held at a target. The examples for this are [grip-force control](software/README.md#example-5-grip-force-control-with-the-tactile-sensor-grip_control-hls3606m) (example 5) and [pinching with the index finger and thumb](software/README.md#example-6-pinching-with-the-index-finger-and-thumb-pinch_control-hls3606m) (example 6); both need the HLS3606M.

HLS3606M support has been checked by compiling only; it has not been tried on real servos yet.

## What you need (overview)

See the **[bill of materials (BOM)](BOM.md)** for every part, US stores, and prices. Rough prices (one right hand, before shipping):

| | Enhanced (STS3032) | Enhanced (HLS3606M) | Original (SCS0009) |
|---|---|---|---|
| One servo | ~$30 | ~$38 | ~$9 |
| Total (US) | ~$510 | ~$575 | ~$340 |
| Total (Japan) | ~¥76,000 | ~¥83,500 | ~¥51,000 |

- A complete AmazingHand (official BOM and assembly guide: [Enhanced](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced), [original](https://github.com/pollen-robotics/AmazingHand)), with three palm parts replaced by the STLs in [Mechanical](mechanical/README.md) (Enhanced or original set; replacing the Enhanced Palm_Shell is optional). The servo driver board and the external supply are not needed
- The palm board (can be ordered fully assembled from JLCPCB)
- Teensy 4.0, 2.54 mm pin headers
- 2 × Paxini PX6AX DP-S2015-Elite (GEN4, or GEN3) and DF53 cables
- A USB-C PD charger or power bank with 9 V output

## About Paxini data

The sensor communication follows Paxini's user manual (supplied with the product).
**Paxini's files (manual, example code, 3D models, taxel coordinate tables, etc.) are not included in this repository.**
To show the taxels at their real positions, the viewer uses `PX6AX-GEN4-DP-S2015-Elite.xlsx` from the product bundle ([Software guide](software/README.md#taxel-coordinate-table)).

This is a personal project and is not affiliated with Pollen Robotics, Paxini, or PJRC.

## License

| What | License |
|---|---|
| Software (`software/`) | [MIT](LICENSE); the sketches based on the AmazingHand examples (`ah_finger_test/`, `ah_demo/`, `finger_monitor/`) are [Apache-2.0](software/LICENSE-Apache-2.0.txt) |
| Palm board (`electronics/`) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Printed parts (`mechanical/`) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), adapted from AmazingHand parts |

See [LICENSES.md](LICENSES.md) for details.

### Based on

- **AmazingHand / AmazingHand Enhanced** by Pollen Robotics, https://github.com/pollen-robotics/AmazingHand
  The mechanical design is CC BY 4.0. The STLs in `mechanical/` are modified from its `R-Hand_Plate`, `R-Top_Shell`, `R-Wrist_Interface` (Enhanced and original versions), the Enhanced `R-Palm_Shell`, and the finger parts `Proximal` and `Distal` (changes are listed in [mechanical/README.md](mechanical/README.md)).
