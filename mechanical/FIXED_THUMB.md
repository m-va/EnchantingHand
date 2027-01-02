English | [日本語](FIXED_THUMB.ja.md) · [← Mechanical](README.md)

# Fixed thumb: 3D-printed parts

<a href="https://m-va.github.io/EnchantingHand/?v=fixed&lang=en"><img src="images/hand_fixed_thumb.png" alt="The hand with the fixed thumb" width="240"></a>

[Move it in 3D](https://m-va.github.io/EnchantingHand/?v=fixed&lang=en)

Printed parts for **AmazingHand Enhanced** and the **original AmazingHand**: palm parts that hold the palm board, and slim fingers that can hold a tactile sensor.

Both sets changed shape a lot on January 1, 2027. All four fingers are now the same, with ball-shaped covers at their bases. The finger parts are shared; only the four palm parts differ between Enhanced and the original. The finger parts and their assembly are on the [finger page](FINGER.md).

**These parts have only been checked by calculation. They have not been printed or assembled yet.** The previous parts are on the pages before the change ([Enhanced](https://github.com/m-va/EnchantingHand/blob/e132902/mechanical/FIXED_THUMB.md), [original](https://github.com/m-va/EnchantingHand/blob/f4dbb15/mechanical/FIXED_THUMB.md)).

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
</table>

- **Always use the four palm parts from one folder together with the two finger-base parts as a set.** Do not mix the Enhanced and original palm parts, and do not use them with parts from before January 1, 2027 (including `Proximal_Slim` and `Palm_Cover`) or with the palm parts of the [rotating thumb](ROTATING_THUMB.md). The two finger-base parts and the Enhanced Top_Shell have the same shapes as those of the rotating thumb (`Finger_*_ball_x3`, `R-Top_Shell_pcbmount_thumb`).
- The fingertip parts, details of the finger parts and the screws you need are on the [finger page](FINGER.md). You need enough for four fingers.
- Coordinates are the same as the original STLs.

## Assembly

The order is the same for Enhanced and the original. The pictures show Enhanced, with the parts added in each step in orange. The order has been checked by calculation; the wiring and how the fingers go into `Hand_Plate` are not checked.

<table>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_done.png" alt="1" width="100"></td>
<td valign="top">

**1.** Build four fingers, as shown on the [finger page](FINGER.md#assembly).

- **On the thumb only, leave off the palm-side cover `Finger_Palm_Cover_ball_x4` for now.** With it on, the palm cover does not go on.

</td>
</tr>
<tr><td colspan="2">

**2.** Fasten the three fingers to `Hand_Plate` and the thumb to `Wrist_Interface`. Use screws with heads no more than 5 mm in diameter and 2 mm high. The screw seats are 1.45 mm deeper than on the original parts, so the screw tips reach further in. Check that they do not touch anything before you tighten them.

</td></tr>
<tr>
<td width="470" align="center"><img src="images/assembly/fixed_1.png" alt="3" width="330"></td>
<td valign="top">

**3.** Fit the palm cover. Keep the three fingers straight and pass the thumb through the hole. Ease the cover on, tilting it slightly (up to about 12°) while you bend and swing the thumb by hand. It does not go on by pushing it straight.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/fixed_2.png" alt="4" width="330"></td>
<td valign="top">

**4.** Fit the palm-side cover of the thumb: bend the thumb about 25°, fit the cover and fasten it with one M2 × 6.

</td>
</tr>
<tr><td colspan="2">

**5.** Fit the palm board ([Electronics guide, section 6](../electronics/README.md#assembling-the-whole-hand)), then lower `Top_Shell` straight on from the back of the hand and fasten it with the original screws.

</td></tr>
<tr><td colspan="2">

**6.** Before switching on the power, move everything slowly by hand through its full range and check that nothing touches.

</td></tr>
</table>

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

**To check on real hardware**

- Whether anything rubs because of over-extrusion or support marks. By calculation, the gap is about 0.3 mm between the ball of the middle finger and `Hand_Plate` and between the ball of the thumb and `Wrist_Interface`, and about 0.5 to 0.7 mm between the bent fingers and the palm and back covers. If something rubs, lightly file the part around the ball, not the ball itself
- The strength of the parts (not calculated)

For the print orientation, see [Printing on the finger page](FINGER.md#printing).

### For the original AmazingHand (`palm/original/`)

The board is the same as for Enhanced and is fixed the same way: its two wrist-side ears are clamped by the Top_Shell screws, and its finger-side slot by the middle finger frame's screw (2.5 × 10). The slot joins the screw positions of Enhanced and the original, so on the original the screw sits at one end of it.

The design and the [order of assembly](#assembly) are the same as for Enhanced. The differences are:

- **Finger spread**: the fingers of the original are spread wider than on Enhanced (middle 6°, ring 13.5°). The palm and back covers are shaped for this spread, and the wrist end is 5 mm shorter.
- **Range of motion** (calculated): the index, middle and ring fingers should not touch the palm parts within their normal range. **Keep the thumb bend within 75°.** At about 76° the fingertip touches the palm cover (about 78° with the previous shape). Two neighbouring fingers touch when both swing towards each other (when straight, after about 8 to 10° each).
- **Tight places** (calculated): about 0.3 mm between the thumb base and both `Wrist_Interface` and the palm cover, about 0.4 to 0.5 mm between the balls of the fingers and `Hand_Plate`, and about 0.5 to 0.7 mm between the bent fingers and the palm and back covers.
- **Not checked yet**: the strength of the parts, the wiring, and how the fingers go into `Hand_Plate`.

## License

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
Adapted from AmazingHand by Pollen Robotics (CC BY 4.0): the Enhanced palm parts from branch `Amazing-Hand-Enhanced`; the original palm parts, `Proximal`, and `Distal` from `cad/` on the main branch (the two covers for the original are adapted from the Enhanced ones).

---

[← Mechanical](README.md)
