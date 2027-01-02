English | [日本語](FINGER.ja.md) · [← Mechanical](README.md)

# Fingers: parts and assembly

<img src="images/assembly/finger_done.png" alt="The finished finger" width="130">

The [fixed-thumb](FIXED_THUMB.md) and [rotating-thumb](ROTATING_THUMB.md) versions share these fingers.

Parts that turn an AmazingHand finger into a slim, round finger (16.2 × 18.3 mm, the original is 23.8 × 24.3 mm) and put a
**Paxini PX6AX GEN4 DP-S2015-Elite** (or a **PX6AX-GEN3 15 mm fingertip sensor**) on the fingertip.
`Link`, `Gimbal`, axles and pins are unchanged.

## How many to build, and from which parts

| Version | Fingers | Qty | Base-segment parts |
|---|---|---|---|
| [Fixed thumb](FIXED_THUMB.md) (Enhanced and original) | All four | 4 | `Finger_Proximal_ball_x4`, `Finger_Palm_Cover_ball_x4` |
| [Rotating thumb](ROTATING_THUMB.md) | Index, middle, ring | 3 | `Finger_Proximal_ball_x3`, `Finger_Palm_Cover_ball_x3` (same shapes as `_x4`) |
| | Thumb | 1 | `Thumb_Proximal_Short`, `Thumb_Palm_Cover_Short`, `Thumb_Link_Short` (20 mm shorter) |

The fingertip parts are the same for every finger. The text and pictures below use the `_x4` names; for the rotating thumb, use the parts in the table instead.

## STL files (`finger/`)

<table>
<tr><th width="170"></th><th>File</th><th>Replaces (original part)</th><th>Qty</th><th>Changes</th></tr>
<tr><th colspan="5" align="left">Finger bases (<code>finger/</code>, for both Enhanced and the original)</th></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Proximal.png" width="130" alt="Finger_Proximal_ball_x4"></td><td><a href="finger/Finger_Proximal_ball_x4.stl"><code>finger/Finger_Proximal_ball_x4.stl</code></a></td><td><code>Proximal</code> + <code>Proximal_Shell</code></td><td>4</td><td>Base segment with a ball-shaped root. Same part for all four fingers</td></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Palm_Cover.png" width="130" alt="Finger_Palm_Cover_ball_x4"></td><td><a href="finger/Finger_Palm_Cover_ball_x4.stl"><code>finger/Finger_Palm_Cover_ball_x4.stl</code></a></td><td><code>Proximal_Shell</code></td><td>4</td><td>Palm-side cover. Same part for all four fingers</td></tr>
<tr><th colspan="5" align="left">Fingertips (<code>finger/</code>, for both Enhanced and the original)</th></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_S2015.png" width="160" alt="Fingertip_S2015"></td><td><a href="finger/Fingertip_S2015.stl"><code>finger/Fingertip_S2015.stl</code></a></td><td><code>Distal</code> + <code>Distal_Shell</code></td><td>4</td><td>Fingertip that holds the Paxini sensor (GEN4 DP-S2015-Elite or GEN3 15 mm fingertip sensor)</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_Cover_S2015.png" width="160" alt="Fingertip_Cover_S2015"></td><td><a href="finger/Fingertip_Cover_S2015.stl"><code>finger/Fingertip_Cover_S2015.stl</code></a></td><td><code>Distal_Shell</code></td><td>4</td><td>Pad-side cover of the fingertip (closes the plug pocket)</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Dummy_S2015_TPU.png" width="160" alt="Dummy_S2015_TPU"></td><td><a href="finger/Dummy_S2015_TPU.stl"><code>finger/Dummy_S2015_TPU.stl</code></a></td><td>(the sensor)</td><td>as needed</td><td>Pad with the sensor's size, for fingers without a sensor. <b>TPU recommended</b></td></tr>
</table>

- The two finger-base parts, `Fingertip_S2015`, and `Fingertip_Cover_S2015` are meant for PLA or PETG. For the dummy pad, **TPU (95A) is recommended**, so the pad is soft.
- The finger-base STLs of the rotating thumb are in [`rotating_thumb/`](ROTATING_THUMB.md#stl-files-rotating_thumb).

### Printing

- Standing the finger base segments and their covers on the fingertip end leaves the least area to support (calculated). Add supports under the flare of the ball.
- The covers have thin walls in places. Remove the supports slowly.

## What you need (per finger)

| Item | Qty | Use |
|---|---|---|
| Paxini PX6AX GEN4 DP-S2015-Elite (or PX6AX-GEN3 15 mm fingertip sensor, mechanical fit only) | 1 | Tactile sensor |
| DF53 cable (included with the sensor or sold separately) | 1 | Sensor → palm board |
| M1.4 × 3 pan-head self-tapping screw | 4 + 1 | Sensor and fingertip cover |
| M2 × 6 pan-head self-tapping screw | 1 | `Finger_Palm_Cover_ball_x4` |
| (without a sensor) `Dummy_S2015_TPU` + M1.4 × 3 pan-head self-tapping screws | 1 + 4 | Instead of the sensor and its cable |
| Axles, pins, Link, Gimbal | — | Same as the original AmazingHand |

## Assembly

In the pictures, orange marks the parts added in that step, and the blue arrows show how they move. The sensor is drawn as the dummy pad, and the cable and plug are simplified.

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
<td width="470" align="center"><img src="images/assembly/finger_4.png" alt="4" width="329"></td>
<td valign="top">

**4.** Assemble the fingertip, `Finger_Proximal_ball_x4`, Link and Gimbal with the axles and pins, as in the original instructions.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_5.png" alt="5" width="161"></td>
<td valign="top">

**5.** Pass the cable under the PIP shaft (①) into `Finger_Proximal_ball_x4` and press it into the slot in the cable-side wall (②).

- **With the finger fully extended**, feed the cable so it is just taut on the fingertip side, then fix it. The slack when the finger bends then all goes into the fingertip's hollow.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_6.png" alt="6" width="341"></td>
<td valign="top">

**6.** Fit `Finger_Palm_Cover_ball_x4` and fasten it with one M2 × 6 (its tongue holds the cable in the slot).

- **On the thumb of the fixed-thumb version only, leave this cover off for now.** It goes on after the palm cover ([fixed-thumb assembly](FIXED_THUMB.md#assembly)).

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_done.png" alt="7" width="130"></td>
<td valign="top">

**7.** Following the official AmazingHand guide, fit the two servos and the finger to the `Finger_Frame` and connect the rods.

- Skip this step for the thumb of the rotating-thumb version, whose servos go into their own frame ([rotating-thumb assembly](ROTATING_THUMB.md#assembly)).

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_7.png" alt="8" width="99"></td>
<td valign="top">

**8.** Run the cable coming out at the base through the base cover and on to the palm. The supplied cable does not reach the board, so lengthen it ([Electronics guide](../electronics/README.md#extending-the-sensor-cables-splicing)).

</td>
</tr>
</table>

## About the parts

![Assembled finger](images/finger_assembled.png)

Below, looking at the finger from its base, the side the sensor cable runs on is called the **cable side**, and the other the **opposite side**.

### Finger_Proximal_ball_x4 (base segment)

![Base segment](images/finger_Proximal_ball.png)

- The original `Proximal`, reshaped to a section with rounded corners. The axle holes are where they were.
- The palm side is closed by `Finger_Palm_Cover_ball_x4`.
- Sensor cable path:
  - At the finger base (MCP joint) the cable runs outside the finger on the cable side, at the height of the MCP axle, so its length hardly changes when the finger bends. That part is hidden under a bulge on the side (the base cover).
  - Inside the finger, the cable is pressed up into a slot in the cable-side wall (a constant 2.3 mm wide, open downwards), and a tongue on the palm-side cover holds it there from below. The slot is almost straight, with a single gentle bend. Sideways only the slot in the base segment holds it, so the cable stays in even if the cover sits a little off to the side.
  - From there it runs just under the PIP axle into the fingertip. The length change when the finger bends is taken up by the cable flexing in a hollow inside the fingertip.

![Cable path (finger cut at the middle, seen from the cable side; the cable in red, its flex as calculated)](images/finger_cable_route.png)

### Finger_Palm_Cover_ball_x4 (palm-side cover)

![Palm-side cover](images/finger_Palm_Cover_ball.png)

- Replaces the `Proximal_Shell`, covering only the palm side.
- Meant for PLA or PETG.
- The opposite side hooks into a groove in the wall; the cable side is held by **one M2 × 6 pan-head self-tapping screw**.
- The base end widens into a ball shape and covers the palm side of the finger root.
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

## To check on real hardware

- Whether the cable and plug fit; whether the cable holds in the slot without slipping or damage; whether it flexes cleanly in the fingertip's hollow when the finger bends
- Whether the screw lengths are right
- Whether the joints (about 0.25 mm between the fingertip and the base segment at the closest point) move freely after printing
- Whether the cover hooks survive printing and fit without play
- The size of the servo rod ball joints (assumed in the design)
- Print orientation (not checked; print with supports)

The sensor's 3D model (Paxini data) is not included. The fingertip STL has a mounting shape that matches the sensor.

## License

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Adapted from `Proximal`, `Distal` and their covers in [AmazingHand](https://github.com/pollen-robotics/AmazingHand) by Pollen Robotics (CC BY 4.0).

---

[← Mechanical](README.md)
