English | [日本語](README.ja.md)　[← Electronics](../README.md)

# Old board v0.5

An older version of the board, for servo control only. To make a new board, use the [current version](../README.md).

> **Do not plug anything into J1/J2.** They are wired wrongly and can damage a tactile sensor.

## Tested

An AmazingHand bought assembled on AliExpress runs the sample programs with a v0.5 board.

[<img src="demo_v05.webp" width="270" alt="An AmazingHand moving with the v0.5 board">](https://www.youtube.com/shorts/S_v_wuMXwpk)

The picture above is the whole 30 s, without sound. You can [watch the smooth video on YouTube](https://www.youtube.com/shorts/S_v_wuMXwpk). Plug USB-C power into the board and the hand moves with the Teensy alone. The board is outside the hand so that you can see it.

If your board still has its manufacturing frame, break the frame off first. The USB-C cable does not fit with the frame on. The manual explains how.

## Files

| File | Contents |
|---|---|
| [`manual_v05.pdf`](manual_v05.pdf) | Manual, in Japanese (removing the frame, power check, soldering, servo connection, assembly, differences from the current version) |
| [`schematic_v05.pdf`](schematic_v05.pdf) | Schematic |
| [`R-Hand_Plate_pcb_v05board.stl`](R-Hand_Plate_pcb_v05board.stl) | Hand_Plate for fitting v0.5 to the original AmazingHand (right hand). Modified from Pollen Robotics' AmazingHand (CC BY 4.0) |

The other printed parts are in [`mechanical/palm/`](../../mechanical/palm/) and the sketches in [`software/`](../../software/README.md).

Besides building the AmazingHand from parts, you can buy one already assembled on AliExpress for about ¥20,000 (rough price, December 2026). The printed parts are for the right hand only, so check that it is a right hand and that the servos are SCS0009.
