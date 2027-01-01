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
<td align="center"><a href="software/README.md"><img src="software/images/tactile_map.png" alt="Tactile sensor map in the PC viewer (simulated data)" height="180"></a></td>
<td align="center"><a href="mechanical/README.md"><img src="mechanical/images/hand_rotating_thumb.png" alt="The hand with the rotating thumb" height="180"></a></td>
</tr>
<tr valign="top">
<td>Palm board with a Teensy 4.0, connectors for 8 servos and up to 4 tactile sensors, and USB-C PD power. KiCad project, Gerbers and JLCPCB data, circuit and Teensy pins, ordering, soldering, installation (Hardware guide).</td>
<td>Teensy sketch that reads the two tactile sensors, and a PC viewer for the taxel maps and forces. Running the AmazingHand servo examples from the PC or on the Teensy alone. Extra: finger linkage viewer (Software guide).</td>
<td>Palm parts modified to hold the board (for Enhanced and for the original), and slim fingers whose tips can hold the tactile sensor. A version with a thumb that rotates from its base is in design.</td>
</tr>
</table>

To build: make the board (1), check the sensors (2), and print the parts (3) for assembly.

> **Status (2026-12)**
> - Works with both **AmazingHand Enhanced (STS3032 servos)** and the **original AmazingHand (SCS0009 servos)**. The board is the same; the printed palm parts differ.
>   On both hands the board is held at three points (the two bottom corners in the board pictures and the slot at the top) ([Mechanical](mechanical/FIXED_THUMB.md#for-the-original-amazinghand-palmoriginal)).
> - The board (v0.7) has been tested on real hardware with one tactile sensor connected. **Two sensors at the same time do not read correctly yet; this is being investigated.** Servos have been tested only on the old board v0.5.
> - Of the examples with servos ([Software](software/README.md), examples 3–10), example 3 (one finger) and example 4 (the whole hand with `ah_demo`, and the 3D view in the viewer) have been tested on real hardware with SCS0009 servos. The others have only been checked by compiling or with simulated data.

## What you need (overview)

You can choose from three hand and servo options. The palm board and the software are the same for all three.

| | Based on the original AmazingHand | Based on AmazingHand Enhanced | Based on Enhanced, with HLS3606M servos |
|---|---|---|---|
| Servo | SCS0009 | STS3032 | HLS3606M |
| One servo | ~$9 | ~$30 | ~$38 |
| Total (no sensors) | ~$230 | ~$430 | ~$495 |
| Total (2 sensors) | ~$340 | ~$540 | ~$605 |
| Total (4 sensors) | ~$450 | ~$650 | ~$715 |

- Totals are rough prices for one right hand, before shipping. The Enhanced-based totals are for the [rotating thumb](mechanical/ROTATING_THUMB.md) (in design), and the original-based ones for the [fixed thumb](mechanical/FIXED_THUMB.md), because the rotating thumb is for Enhanced only. See the **[bill of materials (BOM)](BOM.md)** for every part, US stores, and prices.
- The **HLS3606M** has the same dimensions as the STS3032, so it replaces it with the Enhanced parts unchanged. It has more torque and also takes a motor current (= torque) command.
  To build a Teensy sketch for it, remove the `//` in front of `// #define SERVO_HLS3606M` at the top ([Software](software/README.md#choosing-the-servo-type)).
  The examples that hold a grip force with the tactile sensors ([example 8](software/README.md#example-8-hold-a-grip-force-hls3606m) and [9](software/README.md#example-9-pinch-with-the-index-finger-and-thumb-hls3606m)) need the HLS3606M. HLS3606M support has been checked by compiling only.

Also needed:

- A complete AmazingHand (official BOM and assembly guide: [Enhanced](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced), [original](https://github.com/pollen-robotics/AmazingHand)), with the palm parts (four on Enhanced, three on the original) replaced by the STLs in [Mechanical](mechanical/FIXED_THUMB.md) (Enhanced or original set; on Enhanced, the bases of all four fingers are replaced too). The servo driver board and the external supply are not needed
- The palm board (can be ordered fully assembled from JLCPCB)
- Teensy 4.0, 2.54 mm pin headers
- Paxini PX6AX DP-S2015-Elite sensors (GEN4, or GEN3) and DF53 cables, as many as you use (up to four)
- A USB-C PD charger or power bank with 9 V output

## About Paxini data

The sensor communication follows Paxini's user manual (supplied with the product).
**Paxini's files (manual, example code, 3D models, taxel coordinate tables, etc.) are not included in this repository.**
To show the taxels at their real positions, the viewer uses `PX6AX-GEN4-DP-S2015-Elite.xlsx` from the product bundle ([Software guide](software/README.md#2-add-the-taxel-coordinate-table)).

This is a personal project and is not affiliated with Pollen Robotics, Paxini, or PJRC.

## License

| What | License |
|---|---|
| Software (`software/`) | [MIT](LICENSE); the sketches based on the AmazingHand examples (`sample3_ah_finger_test/`, `sample4_ah_demo/`, `sample5_finger_monitor/`) are [Apache-2.0](software/LICENSE-Apache-2.0.txt) |
| Palm board (`electronics/`) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Printed parts (`mechanical/`) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), adapted from AmazingHand parts |

See [LICENSES.md](LICENSES.md) for details.

### Based on

- **AmazingHand / AmazingHand Enhanced** by Pollen Robotics, https://github.com/pollen-robotics/AmazingHand
  The mechanical design is CC BY 4.0. The STLs in `mechanical/` are modified from its `R-Hand_Plate`, `R-Top_Shell`, `R-Wrist_Interface` (Enhanced and original versions), the Enhanced `R-Palm_Shell`, and the finger parts `Proximal` and `Distal` (changes are listed on the [fixed-thumb](mechanical/FIXED_THUMB.md) and [rotating-thumb](mechanical/ROTATING_THUMB.md) pages).
