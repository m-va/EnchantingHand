English | [日本語](FIXED_THUMB.ja.md) · [← Mechanical](README.md)

# Fixed thumb: 3D-printed parts

<a href="https://m-va.github.io/EnchantingHand/?v=fixed&lang=en"><img src="images/hand_fixed_thumb.png" alt="The hand with the fixed thumb" width="240"></a>

[Move it in 3D](https://m-va.github.io/EnchantingHand/?v=fixed&lang=en)

Printed parts for **AmazingHand Enhanced** and the **original AmazingHand**: palm parts that hold the palm board, and slim fingers that can hold a tactile sensor.

Both sets changed shape a lot on January 1, 2027. All four fingers are now the same, with ball-shaped covers at their bases. The finger parts are shared; only the four palm parts differ between Enhanced and the original.

**The new parts have only been checked by calculation. They have not been printed or assembled yet.** The previous parts are on the pages before the change ([Enhanced](https://github.com/m-va/EnchantingHand/blob/e132902/mechanical/FIXED_THUMB.md), [original](https://github.com/m-va/EnchantingHand/blob/f4dbb15/mechanical/FIXED_THUMB.md)).

All parts are modified from Pollen Robotics' **AmazingHand** (https://github.com/pollen-robotics/AmazingHand, CC BY 4.0)
and are released under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

## STL files

<table>
<tr><th width="170"></th><th>File</th><th>Replaces (original part)</th><th>Qty</th><th>Changes</th></tr>
<tr><th colspan="5" align="left">Palm for AmazingHand Enhanced (<code>palm/enhanced/</code>). Use it with the finger bases below</th></tr>
<tr><td width="170" align="center"><img src="images/palm_Palm_Shell.png" width="130" alt="R-Palm_Shell_fixed"></td><td><a href="palm/enhanced/R-Palm_Shell_fixed.stl"><code>palm/enhanced/R-Palm_Shell_fixed.stl</code></a></td><td><code>R-Palm_Shell</code></td><td>1</td><td>Palm-side cover, redrawn as a whole. About 2.1 mm thick</td></tr>
<tr><td width="170" align="center"><img src="images/palm_Top_Shell.png" width="130" alt="R-Top_Shell_pcbmount_fixed"></td><td><a href="palm/enhanced/R-Top_Shell_pcbmount_fixed.stl"><code>palm/enhanced/R-Top_Shell_pcbmount_fixed.stl</code></a></td><td><code>R-Top_Shell</code></td><td>1</td><td>Back cover, redrawn as a whole. With cut-outs for the Teensy micro-USB and the USB-C</td></tr>
<tr><td width="170" align="center"><img src="images/palm_Hand_Plate.png" width="130" alt="R-Hand_Plate_pcb_fixed"></td><td><a href="palm/enhanced/R-Hand_Plate_pcb_fixed.stl"><code>palm/enhanced/R-Hand_Plate_pcb_fixed.stl</code></a></td><td><code>R-Hand_Plate</code></td><td>1</td><td>Walls between the fingers cut back on both sides to clear the balls. With grooves for the servo cables</td></tr>
<tr><td width="170" align="center"><img src="images/palm_Wrist_Interface.png" width="130" alt="R-Wrist_Interface_pcb_fixed"></td><td><a href="palm/enhanced/R-Wrist_Interface_pcb_fixed.stl"><code>palm/enhanced/R-Wrist_Interface_pcb_fixed.stl</code></a></td><td><code>R-Wrist_Interface</code></td><td>1</td><td>Cut back to clear the ball of the thumb. With pockets under the Teensy pin rows and the USB-C legs</td></tr>
<tr><th colspan="5" align="left">Palm for the original AmazingHand (<code>palm/original/</code>). Use it with the finger bases below</th></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Palm_Shell.png" width="130" alt="R-Palm_Shell_original_fixed"></td><td><a href="palm/original/R-Palm_Shell_original_fixed.stl"><code>palm/original/R-Palm_Shell_original_fixed.stl</code></a></td><td><code>R-Palm_Shell</code></td><td>1</td><td>Palm-side cover, redrawn as a whole. About 2.1 mm thick</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Top_Shell.png" width="130" alt="R-Top_Shell_original_fixed"></td><td><a href="palm/original/R-Top_Shell_original_fixed.stl"><code>palm/original/R-Top_Shell_original_fixed.stl</code></a></td><td><code>R-Top_Shell</code></td><td>1</td><td>Back cover, redrawn as a whole. With a cut-out for the Teensy micro-USB</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Hand_Plate.png" width="130" alt="R-Hand_Plate_original_fixed"></td><td><a href="palm/original/R-Hand_Plate_original_fixed.stl"><code>palm/original/R-Hand_Plate_original_fixed.stl</code></a></td><td><code>R-Hand_Plate</code></td><td>1</td><td>Walls between the fingers cut back on both sides to clear the balls. With grooves for the servo cables (placed for the original servo positions)</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Wrist_Interface.png" width="130" alt="R-Wrist_Interface_original_fixed"></td><td><a href="palm/original/R-Wrist_Interface_original_fixed.stl"><code>palm/original/R-Wrist_Interface_original_fixed.stl</code></a></td><td><code>R-Wrist_Interface</code></td><td>1</td><td>Cut back to clear the ball of the thumb. With pockets under the Teensy pin rows and the USB-C legs</td></tr>
<tr><th colspan="5" align="left">Finger bases (<code>finger/</code>, for both Enhanced and the original)</th></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Proximal.png" width="130" alt="Finger_Proximal_ball_x4"></td><td><a href="finger/Finger_Proximal_ball_x4.stl"><code>finger/Finger_Proximal_ball_x4.stl</code></a></td><td><code>Proximal</code> + <code>Proximal_Shell</code></td><td>4</td><td>Base segment with a ball-shaped root. Same part for all four fingers</td></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Palm_Cover.png" width="130" alt="Finger_Palm_Cover_ball_x4"></td><td><a href="finger/Finger_Palm_Cover_ball_x4.stl"><code>finger/Finger_Palm_Cover_ball_x4.stl</code></a></td><td><code>Proximal_Shell</code></td><td>4</td><td>Palm-side cover. Same part for all four fingers</td></tr>
<tr><th colspan="5" align="left">Fingertips (<code>finger/</code>, for both Enhanced and the original)</th></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_S2015.png" width="160" alt="Fingertip_S2015"></td><td><a href="finger/Fingertip_S2015.stl"><code>finger/Fingertip_S2015.stl</code></a></td><td><code>Distal</code> + <code>Distal_Shell</code></td><td>4</td><td>Fingertip that holds the Paxini sensor (GEN4 DP-S2015-Elite or GEN3 15 mm fingertip sensor)</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_Cover_S2015.png" width="160" alt="Fingertip_Cover_S2015"></td><td><a href="finger/Fingertip_Cover_S2015.stl"><code>finger/Fingertip_Cover_S2015.stl</code></a></td><td><code>Distal_Shell</code></td><td>4</td><td>Pad-side cover of the fingertip (closes the plug pocket)</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Dummy_S2015_TPU.png" width="160" alt="Dummy_S2015_TPU"></td><td><a href="finger/Dummy_S2015_TPU.stl"><code>finger/Dummy_S2015_TPU.stl</code></a></td><td>(the sensor)</td><td>as needed</td><td>Pad with the sensor's size, for fingers without a sensor. <b>TPU recommended</b></td></tr>
</table>

- **Always use the four palm parts from one folder together with the two finger-base parts as a set.** Do not mix the Enhanced and original palm parts, and do not use them with parts from before January 1, 2027 (including `Proximal_Slim` and `Palm_Cover`) or with the palm parts of the [rotating thumb](ROTATING_THUMB.md). The two finger-base parts and the Enhanced Top_Shell have the same shapes as those of the rotating thumb (`Finger_*_ball_x3`, `R-Top_Shell_pcbmount_thumb`).
- You need four sets of finger parts. The two finger-base parts, `Fingertip_S2015`, and `Fingertip_Cover_S2015` are meant for PLA or PETG. For the dummy pad, **TPU (95A) is recommended**, so the pad is soft. For a finger without a sensor, use the dummy pad instead of the sensor.
- Coordinates are the same as the original STLs.

## Palm parts (`palm/`)

The palm parts of Enhanced and the original have different shapes. Use all four parts in the folder that matches your hand.

| Hand | Folder | Modified from | Board screws |
|---|---|---|---|
| AmazingHand Enhanced (STS3032) | [`palm/enhanced/`](palm/enhanced/) | branch `Amazing-Hand-Enhanced` | 3 (two on the wrist side, the slot on the finger side) |
| Original AmazingHand (SCS0009) | [`palm/original/`](palm/original/) | `cad/` on the main branch | 3 (two on the wrist side, the slot on the finger side) |

How to fit the board and route the servo cables is in the [Electronics guide, section 6](../electronics/README.md#6-assembly).

### For AmazingHand Enhanced (`palm/enhanced/`)

- The finger bases are covered by ball-shaped covers centred on the joints, and the palm and back covers reach close to them.
- The palm cover comes close to the bent fingers. Its joint with the back cover has no step.
- The way the board is held, the servo cable grooves, and the shapes for the pins and USB connectors are as before.

**Range of motion** (calculated)

- **Keep the thumb bend within 75°.** At about 76° the fingertip touches the palm cover (about 78° with the previous shape). The example programs do not enforce this limit, so take care when you raise the angles.
- When only one of two neighbouring fingers is deeply bent, they touch earlier as they swing together (for example, with the middle finger bent 80° and the ring finger 15°, the ring finger can swing only about 32° towards the middle finger).
- The thumb tip can touch the tip of the index finger. It does not reach the middle and ring fingers.

**Assembly** (an order checked by calculation; the wiring and how the fingers go into `Hand_Plate` are not checked)

1. Build four identical fingers ([Assembly](#assembly)). **On the thumb only, leave off the palm-side cover `Finger_Palm_Cover_ball_x4` for now.** With it on, the palm cover does not go on.
2. Fasten the fingers to `Hand_Plate` and the thumb to `Wrist_Interface`. Use screws with heads no more than 5 mm in diameter and 2 mm high. The screw seats are 1.45 mm deeper than on the original parts, so the screw tips reach further in. Check that they do not touch anything before you tighten them.
3. Fit the palm cover, then the palm-side cover of the thumb, as shown below. Orange marks the part added in each step.

<table>
<tr>
<td width="470" align="center"><img src="images/assembly/fixed_1.png" alt="1" width="330"></td>
<td valign="top">

**Palm cover**: keep the three fingers straight and pass the thumb through the hole. Ease the cover on, tilting it slightly (up to about 12°) while you bend and swing the thumb by hand. It does not go on by pushing it straight.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/fixed_2.png" alt="2" width="330"></td>
<td valign="top">

**Palm-side cover of the thumb**: bend the thumb about 25°, fit the cover and fasten it with one M2 × 6.

</td>
</tr>
</table>

4. Fit the board ([Electronics guide, section 6](../electronics/README.md#6-assembly)), then lower `Top_Shell` straight on from the back of the hand and fasten it with the original screws.
5. Before switching on the power, move everything slowly by hand through its full range and check that nothing touches.

**To check on real hardware**

- Whether anything rubs because of over-extrusion or support marks. By calculation, the gap is about 0.3 mm between the ball of the middle finger and `Hand_Plate` and between the ball of the thumb and `Wrist_Interface`, and about 0.5 to 0.7 mm between the bent fingers and the palm and back covers. If something rubs, lightly file the part around the ball, not the ball itself
- The strength of the parts (not calculated)

For the print orientation, see [Printing on the rotating-thumb page](ROTATING_THUMB.md#printing).

### For the original AmazingHand (`palm/original/`)

The board is the same as for Enhanced and is fixed the same way: its two wrist-side ears are clamped by the Top_Shell screws, and its finger-side slot by the middle finger frame's screw (2.5 × 10). The slot joins the screw positions of Enhanced and the original, so on the original the screw sits at one end of it.

The design and the [order of assembly](#for-amazinghand-enhanced-palmenhanced) are the same as for Enhanced. The differences are:

- **Finger spread**: the fingers of the original are spread wider than on Enhanced (middle 6°, ring 13.5°). The palm and back covers are shaped for this spread, and the wrist end is 5 mm shorter.
- **Range of motion** (calculated): the index, middle and ring fingers should not touch the palm parts within their normal range. **Keep the thumb bend within 75°.** At about 76° the fingertip touches the palm cover (about 78° with the previous shape). Two neighbouring fingers touch when both swing towards each other (when straight, after about 8 to 10° each).
- **Tight places** (calculated): about 0.3 mm between the thumb base and both `Wrist_Interface` and the palm cover, about 0.4 to 0.5 mm between the balls of the fingers and `Hand_Plate`, and about 0.5 to 0.7 mm between the bent fingers and the palm and back covers.
- **Not checked yet**: the strength of the parts, the wiring, and how the fingers go into `Hand_Plate`.

## Slim finger with a tactile fingertip (`finger/`)

Parts that turn an AmazingHand finger into a slim, round finger (16.2 × 18.3 mm, the original is 23.8 × 24.3 mm) and put a
**Paxini PX6AX GEN4 DP-S2015-Elite** (or a **PX6AX-GEN3 15 mm fingertip sensor**) on the fingertip.
`Link`, `Gimbal`, axles and pins are unchanged.

For the base segment, use `Finger_Proximal_ball_x4` and `Finger_Palm_Cover_ball_x4` (with a ball-shaped root). The pictures below show the previous base segment (`Proximal_Slim` and `Palm_Cover`), but the cable path inside the finger and the screws are the same for the ball-shaped parts.

![Assembled finger](images/finger_assembled.png)

Below, looking at the finger from its base, the side the sensor cable runs on is called the **cable side**, and the other the **opposite side**.

### Finger_Proximal_ball_x4 (base segment)

![Base segment (the picture shows the previous Proximal_Slim)](images/finger_Proximal_Slim.png)

- The original `Proximal`, reshaped to a section with rounded corners. The axle holes are where they were.
- The palm side is closed by `Finger_Palm_Cover_ball_x4`.
- Sensor cable path:
  - At the finger base (MCP joint) the cable runs outside the finger on the cable side, at the height of the MCP axle, so its length hardly changes when the finger bends. That part is hidden under a bulge on the side (the base cover).
  - Inside the finger, the cable is pressed up into a slot in the cable-side wall (a constant 2.3 mm wide, open downwards), and a tongue on the palm-side cover holds it there from below. The slot is almost straight, with a single gentle bend. Sideways only the slot in the base segment holds it, so the cable stays in even if the cover sits a little off to the side.
  - From there it runs just under the PIP axle into the fingertip. The length change when the finger bends is taken up by the cable flexing in a hollow inside the fingertip.

![Cable path (finger cut at the middle, seen from the cable side; the cable in red, its flex as calculated)](images/finger_cable_route.png)

### Finger_Palm_Cover_ball_x4 (palm-side cover)

![Palm-side cover (the picture shows the previous Palm_Cover)](images/finger_Palm_Cover.png)

- Replaces the `Proximal_Shell`, covering only the palm side.
- Meant for PLA or PETG.
- The opposite side hooks into a groove in the wall; the cable side is held by **one M2 × 6 pan-head self-tapping screw**.
- An arm reaches out to the cable side at the base end and closes the underside of the base cover.
- To fit it: tilt it slightly with the cable side down, put the hook on the opposite side into the groove, swing the cable side up and fasten the screw.

### Fingertip_S2015

![Fingertip_S2015](images/finger_Fingertip_S2015.png)

- The original `Distal` (bone) and `Distal_Shell` (cover) combined into one part that holds the sensor.
- The sensor goes in from the pad side and is held from the back by **four M1.4 × 3 pan-head self-tapping screws**.
- The sensor stands slightly proud of the fingertip, so it is the first thing to touch an object.
- **Both GEN4 and GEN3 fit.** Only the mechanical fit is checked; GEN3 has not been tested with the palm board and firmware.
- It is hollow inside; the cable flexes there when the finger bends. The hollow is a single passage without steps, from the joint to the plug.

### Fingertip_Cover_S2015 (pad-side cover of the fingertip)

![Fingertip_Cover_S2015](images/finger_Fingertip_Cover_S2015.png)

- Covers the pad side of the fingertip and closes the pocket for the plug and cable.
- Fitted like the palm-side cover of the base segment; the cable side is held by **one M1.4 × 3 pan-head self-tapping screw** (the same screw as for the sensor).
- Use `Fingertip_S2015` with `Fingertip_Cover_S2015` from the same version. Their shape and screw positions changed on 2026-12-24, so they do not fit parts printed from earlier files.
- PLA or PETG. Print it with its flat face on the bed; no supports needed.

### Dummy_S2015_TPU (pad for fingers without a sensor)

![Dummy_S2015_TPU](images/finger_Dummy_S2015_TPU.png)

![Fitted to the fingertip](images/finger_dummy_on_tip.png)

- A pad that takes the place of the sensor on a slim finger without one. The fingers look the same and the fingertip is soft.
- About the size of the sensor. Our own shape, not taken from the sensor's 3D model.
- Fitted like the sensor, with **four M1.4 × 3 pan-head self-tapping screws** from the back. If the screws do not hold, glue it.
- **TPU (95A) recommended.** Print it with its flat back on the bed; no supports needed.
- Fit the fingertip cover on fingers without a sensor too (it closes the hollow).

### Bending

![Bending](images/finger_flexed.png)

The PIP joint moves from slightly hyperextended (−6.5°) to 74°, about the same as the original finger.

### What you need (per finger)

| Item | Qty | Use |
|---|---|---|
| Paxini PX6AX GEN4 DP-S2015-Elite (or PX6AX-GEN3 15 mm fingertip sensor, mechanical fit only) | 1 | Tactile sensor |
| DF53 cable (included with the sensor or sold separately) | 1 | Sensor → palm board |
| M1.4 × 3 pan-head self-tapping screw | 4 + 1 | Sensor and fingertip cover |
| M2 × 6 pan-head self-tapping screw | 1 | `Finger_Palm_Cover_ball_x4` |
| (without a sensor) `Dummy_S2015_TPU` + M1.4 × 3 pan-head self-tapping screws | 1 + 4 | Instead of the sensor and its cable |
| Axles, pins, Link, Gimbal | — | Same as the original AmazingHand |

### Assembly


In the pictures, orange marks the parts added in that step, and the blue arrows show how they move. The sensor is drawn as the dummy pad, and the cable and plug are simplified.
For the palm parts, see [Electronics guide, section 6](../electronics/README.md#6-assembly).

<table>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_1.png" alt="1" width="156"></td>
<td valign="top">

**1.** With the fingertip cover off, plug the cable into the sensor.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_2.png" alt="2" width="428"></td>
<td valign="top">

**2.** Fit the sensor into the fingertip from the pad side and fasten it from the back with four M1.4 × 3 screws.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_3.png" alt="3" width="348"></td>
<td valign="top">

**3.** Lay the cable in the fingertip's hollow, pointing towards the finger base, then fit the fingertip cover and fasten it with one M1.4 × 3. Do not pinch the cable.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_4.png" alt="4" width="265"></td>
<td valign="top">

**4.** Assemble the fingertip, `Finger_Proximal_ball_x4`, Link and Gimbal with the axles and pins, as in the original instructions.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_5.png" alt="5" width="131"></td>
<td valign="top">

**5.** Pass the cable under the PIP shaft (①) into `Finger_Proximal_ball_x4` and press it into the slot in the cable-side wall (②).

- **With the finger fully extended**, feed the cable so it is just taut on the fingertip side, then fix it. The slack when the finger bends then all goes into the fingertip's hollow.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_6.png" alt="6" width="228"></td>
<td valign="top">

**6.** Fit `Finger_Palm_Cover_ball_x4` and fasten it with one M2 × 6 (its tongue holds the cable in the slot).

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_7.png" alt="7" width="99"></td>
<td valign="top">

**7.** Run the cable coming out at the base through the base cover and on to the palm. The supplied cable does not reach the board, so lengthen it ([Electronics guide](../electronics/README.md#extending-the-sensor-cables-splicing)).

</td>
</tr>
</table>

### To check on real hardware

- Whether the cable and plug fit; whether the cable holds in the slot without slipping or damage; whether it flexes cleanly in the fingertip's hollow when the finger bends
- Whether the screw lengths are right
- Whether the joints (about 0.25 mm between the fingertip and the base segment at the closest point) move freely after printing
- Whether the cover hooks survive printing and fit without play
- The size of the servo rod ball joints (assumed in the design)
- Print orientation (not checked; print with supports)

The sensor's 3D model (Paxini data) is not included. The fingertip STL has a mounting shape that matches the sensor.

## License

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
Adapted from AmazingHand by Pollen Robotics (CC BY 4.0): the Enhanced palm parts from branch `Amazing-Hand-Enhanced`; the original palm parts, `Proximal`, and `Distal` from `cad/` on the main branch (the two covers for the original are adapted from the Enhanced ones).

---

[← Mechanical](README.md)
