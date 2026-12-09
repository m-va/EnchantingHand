English | [日本語](BOM.ja.md) · [← Top page](README.md)

# Bill of materials (BOM)

Everything needed for one EnchantingHand (right hand), with stores that are easy to order from in the US.
It covers both **AmazingHand Enhanced** and the **original AmazingHand**. Only section 1 (the hand itself) and one screw in section 2 differ.

- Prices are **rough estimates as of November 2026**, before tax and shipping. Check the store for current prices and stock.
- Many links are search pages. Any part with the same specification is fine.

## 1. AmazingHand parts

### 1A. AmazingHand Enhanced

From the [official AmazingHand Enhanced BOM](https://docs.google.com/spreadsheets/d/180ta_jQhF-YGHinabTnSPGtvGcQORVJ9lFrNiKcSqUE/edit?gid=1269903342#gid=1269903342),
**without the WaveShare servo driver board and the external 6 V supply**, which the palm board replaces.

| Part | Qty | Where to buy (example) | Unit price (approx.) | Subtotal |
|---|---|---|---|---|
| Feetech STS3032 serial bus servo | 8 | [AliExpress](https://www.aliexpress.us/item/1005007827813221.html) (the official BOM's link) | ~$30 | ~$240 |
| Ball joint M2 × L19 | 16 | [Search Amazon](https://www.amazon.com/s?k=M2+L19+ball+joint+tie+rod+end) (20-pack) | ~$10 / 20 | ~$10 |
| Threaded rod M2 × 300 mm | 1 | [Search Amazon](https://www.amazon.com/s?k=M2+threaded+rod+300mm) | ~$6 | ~$6 |
| Dowel pin Ø2 × 10 mm | 8 | [Search Amazon](https://www.amazon.com/s?k=2mm+x+10mm+dowel+pin) | ~$7 / pack | ~$7 |
| Dowel pin Ø2 × 16 mm | 8 | [Search Amazon](https://www.amazon.com/s?k=2mm+x+16mm+dowel+pin) | ~$7 / pack | ~$7 |
| Bushing igus GFM-0608-04 (6 mm ID / 8 mm OD) | 8 | [igus](https://www.igus.com/search?q=GFM-0608-04) | ~$1.50 | ~$12 |
| Self-tapping screw for plastic, 2.5 × 6 | 16 | [Search Amazon](https://www.amazon.com/s?k=M2.5+self+tapping+screws+plastic+assortment) (assortment) | ~$10 | ~$10 (both sizes) |
| Self-tapping screw for plastic, 2.5 × 8 | 30 | same as above | | |
| Washer M2.5, 8 mm OD | 4 | [Search Amazon](https://www.amazon.com/s?k=M2.5+washer+8mm+OD) | ~$5 / pack | ~$5 |
| 3D-printing filament (PLA / PETG) | ~300 g | your own | | ~$7 |
| **Subtotal** | | | | **~$305** |

- An M2 tap is also handy for assembling AmazingHand (see the notes in the official BOM).

#### With HLS3606M servos

If you use the Feetech **HLS3606M** instead of the STS3032 (same dimensions as the STS3032; 6 kg·cm of torque, and it takes a motor current command), only the servo row changes.
Each servo costs about $8 more, so **about $65 more** for 8.

| Part | Qty | Where to buy (example) | Unit price (approx.) | Subtotal |
|---|---|---|---|---|
| Feetech HLS3606M serial bus servo | 8 | [Amazon](https://www.amazon.com/dp/B0GVJZ658G) (4-pack, $150.99) | ~$38 | ~$302 |
| Ball joints, threaded rod, dowel pins, bushings, self-tapping screws, washers, filament | | same as the table above | | ~$65 |
| **Subtotal** | | | | **~$370** |

- Prices vary a lot between sellers; some AliExpress and eBay listings are cheaper.
- With the HLS3606M you can run the examples that control the grip force with the tactile sensors (examples 5 and 6 in [Software](software/README.md)).

### 1B. Original AmazingHand

From the [official BOM of the original AmazingHand](https://docs.google.com/spreadsheets/d/1QH2ePseqXjAhkWdS9oBYAcHPrxaxkSRCgM_kOK0m52E/edit?gid=1269903342#gid=1269903342),
**without the WaveShare servo driver board (or the Arduino Mega and Feetech TTL Linker) and the external 5 V supply**, which the palm board replaces.
Everything except the servos is the same as for Enhanced.

| Part | Qty | Where to buy (example) | Unit price (approx.) | Subtotal |
|---|---|---|---|---|
| Feetech SCS0009 serial bus servo | 8 | [Seeed Studio](https://www.seeedstudio.com/) (search "SCS0009") | ~$9 | ~$72 |
| Ball joints, threaded rod, dowel pins, bushings, self-tapping screws, washers, filament | | same as the table in 1A | | ~$64 |
| **Subtotal** | | | | **~$135** |

- The official build plugs the SCS0009 straight into the same WaveShare board as the STS3032, so it should also plug straight into the palm board's servo connectors (3-pin, Molex 5264 type). Not yet checked with real servos.
- The servos run from the board's 6 V (SCS0009 rating 4.8–6 V). The official BOM's 5 V supply is not needed.

## 2. Parts added by EnchantingHand

| Part | Qty | Where to buy (example) | Unit price (approx.) | Subtotal |
|---|---|---|---|---|
| Palm board (assembled) | 1 | [JLCPCB](https://jlcpcb.com/) ([how to order](electronics/README.md#2-ordering-the-board-jlcpcb)) | **~$38** | ~$38 * |
| Teensy 4.0 | 1 | [PJRC](https://www.pjrc.com/store/teensy40.html) | $23.80 | $23.80 |
| Pin header 2.54 mm, 1 row (2 × 14 pins) | 1 | [Adafruit](https://www.adafruit.com/product/392) | ~$1 | ~$1 |
| Paxini PX6AX DP-S2015-Elite (tactile sensor, **GEN4 or GEN3**) | 2 | AliExpress: [GEN4](https://www.aliexpress.us/item/1005013487562241.html), [GEN3](https://www.aliexpress.us/item/1005010388292686.html) | ~$45–60 | ~$110 ** |
| DF53 cable (8 pin) | 2 | included with the sensor (about 130 mm; too short to reach the board, so it is lengthened) | | |
| Wire for the extension (about AWG30, stranded) and heat-shrink tubing (Ø1.5 / Ø5 mm) | as needed | what you have on hand ([how to splice](electronics/README.md#extending-the-sensor-cables-splicing)) | | |
| USB-C PD charger or power bank (**9 V / 3 A output**, 30 W or more) | 1 | e.g. [Anker Nano 30 W](https://www.anker.com/collections/30w-usb-c-power-adapter) | ~$20 | ~$20 |
| USB cable (micro-B, PC to Teensy) | 1 | your own | | |
| Self-tapping screw 2.5 × 10 (board's top slot) | 1 | [Search Amazon](https://www.amazon.com/s?k=M2.5+x+10+self+tapping+screw) | | ~$10 (3 kinds) |
| Pan-head self-tapping screw M1.4 × 3 (sensor and fingertip cover) | 10 | [Search Amazon](https://www.amazon.com/s?k=M1.4+x+3+self+tapping+screw) | | |
| Pan-head self-tapping screw M2 × 6 (finger cover) | 2 | [Search Amazon](https://www.amazon.com/s?k=M2+x+6+pan+head+self+tapping+screw) | | |
| **Subtotal** | | | | **~$203** |

\* **The board is ordered from JLCPCB with assembly, in a minimum of 5 boards.** About $38 per board, so the minimum order of 5 is **about $190** (plus shipping and duties).
Ready-made boards are also planned.

\*\* **Either the GEN4 or the GEN3 Paxini sensor can be used.**
- Both fit the fingertip part (`Fingertip_S2015`) with the same four M1.4 × 3 screws. According to the manuals, the connector (DF53) and the pinout are also the same.
- The Teensy sketch and the PC viewer support both. For a GEN3, set `SENSOR_GEN` of its connector to 3 (it can be mixed with GEN4) ([Software guide](software/README.md#example-1-sensor-values-as-text-paxini_test)). The GEN3 support follows the manual and has not been tested on a real sensor yet.
- AliExpress prices change a lot (late November 2026: GEN4 ¥8,228 ≈ $55, GEN3 ¥8,735 ≈ $58 on the Japanese site; about a week earlier they were around ¥6,000–7,000).

### Optional

| Part | Qty | Where to buy (example) | Use |
|---|---|---|---|
| 1.27 mm pin header | a few | [Search DigiKey](https://www.digikey.com/en/products/result?keywords=1.27mm%20pin%20header%201x10) | J13 (UART4), J14 (PROG button) |
| TPU filament | a little | your own | Pads for fingers without a sensor (`Dummy_S2015_TPU`) |

## Estimated total (one right hand)

| | Enhanced (STS3032) | Enhanced (HLS3606M) | Original (SCS0009) |
|---|---|---|---|
| 1. AmazingHand parts | ~$305 | ~$370 | ~$135 |
| 2. Parts added by EnchantingHand (one board, two sensors) | ~$206 | ~$206 | ~$206 |
| **Total** | **~$510** | **~$575** | **~$340** |

These totals are for two tactile sensors (index finger and thumb). Each extra sensor adds about $55; the board takes up to four.

If you order 5 boards, add the other 4 (~$164).

---

[← Top page](README.md)
