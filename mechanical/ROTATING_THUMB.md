English | [日本語](ROTATING_THUMB.ja.md) · [← Mechanical](README.md)

# Rotating thumb (in design)

<a href="https://m-va.github.io/EnchantingHand/?v=turn&lang=en"><img src="images/hand_rotating_thumb.png" alt="The hand with the rotating thumb" width="300"></a>

[Move it in 3D](https://m-va.github.io/EnchantingHand/?v=turn&lang=en)

A design for the AmazingHand Enhanced (right hand) whose thumb turns widely from its base. It still uses 8 servos.

> **The shapes and the motion have only been checked by calculation. Nothing has been printed or assembled.** Strength has been calculated only for the bearing bar, the legs of `Hand_Plate` and the wrist part (rough estimates for the legs and the wrist part).

## Motion

![Open hand, thumb to index, middle and ring](images/rotating_thumb_poses.png)

From the left: the open hand, then the thumb moved to the index, middle and ring fingers.

- One of the two thumb servos turns the base and the other bends the thumb. There is no side swing. With only one servo bending it, the bending force is about half that of the [fixed thumb](FIXED_THUMB.md), which uses two.
- The base turns 0–150°. From 120° on, bend the thumb no more than 50°.
- The gap between the base cover and the palm opens to about 4–5 mm as the thumb turns and closes to about 1 mm as it opens again. **Keep fingers and cables out of it.**
- The index, middle and ring fingers move almost as on the original AmazingHand Enhanced. When only one of two neighbouring fingers is deeply bent, however, they touch earlier as they swing together (for example, with the middle finger bent 80° and the ring finger 15°, the ring finger can swing only about 32° towards the middle finger). Limit the side swing in these poses.

## How it works

![Without the covers, and the back of the hand](images/rotating_thumb_inside_back.png)

Left: without the covers. Right: the back of the hand.

- Both thumb servos sit in one frame (`Thumb_Servo_Frame`), and the whole frame turns.
- The output shaft of the turning servo is fixed to the wrist part. A bearing supports the other end, held by a bar on two legs that are part of `Hand_Plate`.
- Covers that turn with the thumb enclose the servos and the linkage. With the thumb open, the front of the cover is nearly flat and continues the palm. Whether it can hold objects has not been tried yet.
- The bases of the three fingers also have ball-shaped covers, centred on the joints.

## STL files (`rotating_thumb/`)

| File | Qty | Part |
|---|---|---|
| [`Finger_Proximal_ball_x3.stl`](rotating_thumb/Finger_Proximal_ball_x3.stl) | 3 | Index, middle and ring fingers (same part), base segment with a ball-shaped root |
| [`Finger_Palm_Cover_ball_x3.stl`](rotating_thumb/Finger_Palm_Cover_ball_x3.stl) | 3 | Index, middle and ring fingers (same part), palm-side cover |
| [`Thumb_Proximal_Short.stl`](rotating_thumb/Thumb_Proximal_Short.stl) | 1 | Thumb, base segment, 20 mm shorter |
| [`Thumb_Palm_Cover_Short.stl`](rotating_thumb/Thumb_Palm_Cover_Short.stl) | 1 | Thumb, palm-side cover |
| [`Thumb_Link_Short.stl`](rotating_thumb/Thumb_Link_Short.stl) | 1 | Thumb Link, 20 mm shorter |
| [`Thumb_Servo_Frame.stl`](rotating_thumb/Thumb_Servo_Frame.stl) | 1 | Holds both thumb servos and turns at the base |
| [`Thumb_Bearing_Bar.stl`](rotating_thumb/Thumb_Bearing_Bar.stl) | 1 | Bar that holds the bearing and supports the fingertip end of the rotation axis |
| [`Thumb_Base_Cover_Palm.stl`](rotating_thumb/Thumb_Base_Cover_Palm.stl) | 1 | Thumb base cover, palm side |
| [`Thumb_Base_Cover_Back.stl`](rotating_thumb/Thumb_Base_Cover_Back.stl) | 1 | Thumb base cover, back side |
| [`R-Hand_Plate_pcb_thumb.stl`](rotating_thumb/R-Hand_Plate_pcb_thumb.stl) | 1 | Replaces <code>R-Hand_Plate</code>; includes the two legs for the bar |
| [`R-Wrist_Interface_pcb_thumb.stl`](rotating_thumb/R-Wrist_Interface_pcb_thumb.stl) | 1 | Replaces <code>R-Wrist_Interface</code>; includes the fixed end of the thumb axis. The turning servo is held by its supplied horn |
| [`R-Palm_Shell_thumb.stl`](rotating_thumb/R-Palm_Shell_thumb.stl) | 1 | Replaces <code>R-Palm_Shell</code> |
| [`R-Top_Shell_pcbmount_thumb.stl`](rotating_thumb/R-Top_Shell_pcbmount_thumb.stl) | 1 | Replaces <code>R-Top_Shell</code> |

- Always use these parts as a set. The shapes changed a lot in December 2026, and `R-Palm_Shell_thumb`, `R-Top_Shell_pcbmount_thumb` and `R-Wrist_Interface_pcb_thumb` changed again on January 1, 2027, so do not mix them with parts downloaded before that. On January 2, 2027 `R-Wrist_Interface_pcb_thumb` changed again to take the supplied servo horn instead of printed splines; the other parts did not change. They cannot be mixed with the palm parts of the [fixed-thumb version](FIXED_THUMB.md).
- All four fingertips are the same as in the fixed-thumb version: [`Fingertip_S2015`](finger/Fingertip_S2015.stl), [`Fingertip_Cover_S2015`](finger/Fingertip_Cover_S2015.stl), and a sensor or the [dummy pad](finger/Dummy_S2015_TPU.stl) (see the [finger page](FINGER.md)).
- The Links of the three fingers, all four Gimbals, the Finger_Frames of the three fingers, the axles and the rods are the original AmazingHand Enhanced parts.

### Printing

- For the finger parts, see [Printing on the finger page](FINGER.md#printing).
- The thumb base covers and other covers have thin walls in places. Remove the supports slowly.

## Extra hardware

| Item | Qty | Use |
|---|---|---|
| Bearing MR84ZZ (4 × 8 × 3 mm) | 1 | Thumb rotation axis |
| M4 × 20 countersunk screw | 1 | Thumb rotation axis |
| 2.5 × 12 self-tapping screw | 1 | Bearing bar (next to the ring) |
| 2.5 × 10 self-tapping screw | 1 | Bearing bar (other end) |
| 2 × 8 self-tapping screw | 4 | Base covers (3), `Palm_Shell` (1) |
| 2 × 16 self-tapping screw | 1 | Joins the two base covers |
| M2 × 5 machine screw (head 4 mm or less in diameter) | 4 | Horn of the turning servo |
| Round metal horn supplied with the servo | 1 | Turning servo. Disc 18 mm in diameter and 2 mm thick, 4.5 mm high in all, eight M2 threads on a 12 mm circle. Check the size of your horn before printing |
| Screws for the slim fingers | for 4 fingers | See [What you need on the finger page](FINGER.md#what-you-need-per-finger) |

See the [BOM](../BOM.md#3-parts-added-by-the-rotating-thumb) for where to buy them and prices.

The thumb has a single rod. Set it to 27.0 mm between the ball centres.

## Assembly

This order has been checked by calculation, without the wiring.

In the pictures, orange marks the parts added in that step, and the blue arrows show how they move. Servos, rods, screws and the board are simplified.

<table>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_done.png" alt="1" width="100"></td>
<td valign="top">

**1.** Build three fingers: index, middle and ring. See the [finger page](FINGER.md#assembly).

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_2.png" alt="2" width="450"></td>
<td valign="top">

**2.** Put the M4 countersunk screw through the servo frame from the inside, then fit the two servos.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_3a.png" alt="3a" width="400"><br><img src="images/assembly/rotating_3.png" alt="3" width="330"></td>
<td valign="top">

**3.** Put the round horn supplied with the servo into the pocket of the wrist part, with its raised centre facing up. From inside the tube on the wrist side, drive four M2 × 5 screws into the threads of the horn (the other four threads stay empty).

Then, with the thumb in the open position, put the shaft of the turning servo into the horn and fasten it with the servo screw through the centre hole on the wrist side. The shaft teeth are 14.4° apart, so set the exact angle in software.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_4.png" alt="4" width="420"></td>
<td valign="top">

**4.** Bend the fingers about 45° and insert them into `Hand_Plate` from the palm side. Insert the index and middle fingers shifted towards the fingertips, then move them back towards the wrist as you lower them. With a finger bent 60° or more, a tool reaches the screws at its base.

</td>
</tr>
<tr><td colspan="2">

**5.** Press the bearing into the ring of the bar. Straighten the fingers, place the bar on the two legs of `Hand_Plate` from the palm side and fasten it with two screws: 2.5 × 12 next to the ring, 2.5 × 10 at the other end. The screw heads must fit into 5 mm holes.

<img src="images/assembly/rotating_5.png" alt="5" width="760">

</td></tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_6.png" alt="6" width="300"></td>
<td valign="top">

**6.** Pass the thumb servo cables through the slot in the wrist part and turn the thumb to 30–60°. Lower `Hand_Plate` from the back of the hand, shifted slightly towards the fingertips, and move it back towards the wrist so that the bearing slides onto the end of the M4 screw. Fasten it to the wrist part with three screws.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_7.png" alt="7" width="300"></td>
<td valign="top">

**7.** Build the thumb as shown on the [finger page](FINGER.md#assembly), then fit it together with the rod. Of the base covers, fit only `Thumb_Base_Cover_Back`: turn the thumb to 135–150° and fasten it with one 2 × 8 screw. Leave `Thumb_Base_Cover_Palm` off for now; with it on, `Palm_Shell` does not go in.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_8.png" alt="8" width="340"></td>
<td valign="top">

**8.** Turn the thumb to about 90°, straighten the fingers and fit `Palm_Shell` from the palm side. Push it straight in: 1 mm to either side, it rubs or catches. Fasten it with one 2 × 8 screw from the palm side and four screws from the wrist side.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_9.png" alt="9" width="300"></td>
<td valign="top">

**9.** Turn the thumb to 0–60°, put on `Thumb_Base_Cover_Palm` from the outside and fasten it with two 2 × 8 screws and one 2 × 16 screw. Use a thin screwdriver, because one of the holes is deep.

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_10.png" alt="10" width="361"></td>
<td valign="top">

**10.** Mount the palm board ([Electronics guide, section 6](../electronics/README.md#6-assembly)), then put on `Top_Shell` from the back of the hand and fasten it with the original screws.

</td>
</tr>
<tr><td colspan="2">

**11.** Before switching on the power, move everything slowly by hand through its full range and check that nothing touches.

</td></tr>
</table>

## To check on a real hand

- Rubbing caused by oversize prints or support marks, especially between the bent fingers and the finger-side edge of `Palm_Shell` (the gap is about 0.6 mm at its narrowest), the balls at the finger bases and the edges around them, the balls and `Hand_Plate`, and the thumb base covers and the parts around them. If you need to file, file the surrounding part, not the ball
- Strength of the legs of `Hand_Plate`, of the three screws between `Hand_Plate` and the wrist part, of the finger parts and of the covers
- Whether the four M2 screws that hold the horn of the turning servo (all on one side) are enough and stay tight
- Whether the ends of the finger base screws touch anything (their seats are 1.45 mm deeper than the original)
- Whether the flat front of the thumb base cover can hold objects, and with enough force
- Routing of the servo and sensor cables
- Clearance between `Top_Shell` and the servos

The [software](../software/README.md) examples work with the rotating thumb after changing one setting ([how to](../software/README.md#using-the-rotating-thumb)).

## License

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
Adapted from parts of AmazingHand Enhanced and AmazingHand by Pollen Robotics (CC BY 4.0). Main changes: a thumb that rotates from its base, with its supports and covers; a shorter thumb; ball-shaped finger bases; and palm parts reshaped to fit.

---

[← Mechanical](README.md)
