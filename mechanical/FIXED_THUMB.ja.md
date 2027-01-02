[English](FIXED_THUMB.md) | 日本語　[← メカ](README.ja.md)

# 親指固定版：3D プリント部品

<a href="https://m-va.github.io/EnchantingHand/?v=fixed&lang=ja"><img src="images/hand_fixed_thumb.png" alt="親指固定版の完成イメージ" width="240"></a>

[3D で動かす](https://m-va.github.io/EnchantingHand/?v=fixed&lang=ja)

**AmazingHand Enhanced** と **オリジナルの AmazingHand** 用の印刷部品です。2027年1月1日に、両方とも形を大きく変えました。4本とも同じ指で、付け根に球状のカバーが付きます。指の部品は両方共通で、手のひらの部品4つだけが違います。指の部品と組み立ては[指のページ](FINGER.ja.md)にまとめています。

**これらの部品は計算で確かめただけで、まだ印刷も組み立てもしていません。** 前の形の部品は、変更前のページにあります（[Enhanced 用](https://github.com/m-va/EnchantingHand/blob/e132902/mechanical/FIXED_THUMB.ja.md)、[オリジナル用](https://github.com/m-va/EnchantingHand/blob/f4dbb15/mechanical/FIXED_THUMB.ja.md)）。

どれも Pollen Robotics の **AmazingHand**（https://github.com/pollen-robotics/AmazingHand 、CC BY 4.0）の部品を改変したもので、
[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) で公開します。

## STL ファイル

<table>
<tr><th width="170"></th><th>ファイル</th><th>置き換える元の部品</th><th>数</th><th>変更点</th></tr>
<tr><th colspan="5" align="left">AmazingHand Enhanced 用の手のひら（<code>palm/enhanced/</code>）。次の指の根元側と組で使う</th></tr>
<tr><td width="170" align="center"><img src="images/palm_Palm_Shell.png" width="130" alt="R-Palm_Shell_fixed"></td><td><a href="palm/enhanced/R-Palm_Shell_fixed.stl"><code>palm/enhanced/R-Palm_Shell_fixed.stl</code></a></td><td><code>R-Palm_Shell</code></td><td>1</td><td>手のひらのカバー。全体を作り直した。厚さ約 2.1 mm</td></tr>
<tr><td width="170" align="center"><img src="images/palm_Top_Shell.png" width="130" alt="R-Top_Shell_pcbmount_fixed"></td><td><a href="palm/enhanced/R-Top_Shell_pcbmount_fixed.stl"><code>palm/enhanced/R-Top_Shell_pcbmount_fixed.stl</code></a></td><td><code>R-Top_Shell</code></td><td>1</td><td>手の甲のカバー。全体を作り直した。Teensy の micro-USB と USB-C 用の切り欠きつき</td></tr>
<tr><td width="170" align="center"><img src="images/palm_Hand_Plate.png" width="130" alt="R-Hand_Plate_pcb_fixed"></td><td><a href="palm/enhanced/R-Hand_Plate_pcb_fixed.stl"><code>palm/enhanced/R-Hand_Plate_pcb_fixed.stl</code></a></td><td><code>R-Hand_Plate</code></td><td>1</td><td>指の間の壁を両側から削り、球の通り道を空けた。サーボケーブル用の溝つき</td></tr>
<tr><td width="170" align="center"><img src="images/palm_Wrist_Interface.png" width="130" alt="R-Wrist_Interface_pcb_fixed"></td><td><a href="palm/enhanced/R-Wrist_Interface_pcb_fixed.stl"><code>palm/enhanced/R-Wrist_Interface_pcb_fixed.stl</code></a></td><td><code>R-Wrist_Interface</code></td><td>1</td><td>親指の球の通り道を削った。Teensy のピン列と USB-C の脚の下にくぼみつき</td></tr>
<tr><th colspan="5" align="left">オリジナルの AmazingHand 用の手のひら（<code>palm/original/</code>）。次の指の根元側と組で使う</th></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Palm_Shell.png" width="130" alt="R-Palm_Shell_original_fixed"></td><td><a href="palm/original/R-Palm_Shell_original_fixed.stl"><code>palm/original/R-Palm_Shell_original_fixed.stl</code></a></td><td><code>R-Palm_Shell</code></td><td>1</td><td>手のひらのカバー。全体を作り直した。厚さ約 2.1 mm</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Top_Shell.png" width="130" alt="R-Top_Shell_original_fixed"></td><td><a href="palm/original/R-Top_Shell_original_fixed.stl"><code>palm/original/R-Top_Shell_original_fixed.stl</code></a></td><td><code>R-Top_Shell</code></td><td>1</td><td>手の甲のカバー。全体を作り直した。Teensy の micro-USB 用の切り欠きつき</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Hand_Plate.png" width="130" alt="R-Hand_Plate_original_fixed"></td><td><a href="palm/original/R-Hand_Plate_original_fixed.stl"><code>palm/original/R-Hand_Plate_original_fixed.stl</code></a></td><td><code>R-Hand_Plate</code></td><td>1</td><td>指の間の壁を両側から削り、球の通り道を空けた。サーボケーブル用の溝つき（オリジナルのサーボの位置に合わせたもの）</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Wrist_Interface.png" width="130" alt="R-Wrist_Interface_original_fixed"></td><td><a href="palm/original/R-Wrist_Interface_original_fixed.stl"><code>palm/original/R-Wrist_Interface_original_fixed.stl</code></a></td><td><code>R-Wrist_Interface</code></td><td>1</td><td>親指の球の通り道を削った。Teensy のピン列と USB-C の脚の下にくぼみつき</td></tr>
<tr><th colspan="5" align="left">指の根元側（<code>finger/</code>、Enhanced・オリジナル共通）</th></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Proximal.png" width="130" alt="Finger_Proximal_ball_x4"></td><td><a href="finger/Finger_Proximal_ball_x4.stl"><code>finger/Finger_Proximal_ball_x4.stl</code></a></td><td><code>Proximal</code> + <code>Proximal_Shell</code></td><td>4</td><td>指の根元側。付け根が球状。4本とも同じ</td></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Palm_Cover.png" width="130" alt="Finger_Palm_Cover_ball_x4"></td><td><a href="finger/Finger_Palm_Cover_ball_x4.stl"><code>finger/Finger_Palm_Cover_ball_x4.stl</code></a></td><td><code>Proximal_Shell</code></td><td>4</td><td>腹側のカバー。4本とも同じ</td></tr>
</table>

- **同じフォルダの手のひら4つと、指の根元側2種は、必ず組で使ってください。** Enhanced 用とオリジナル用の手のひらの部品、2027年1月1日より前の部品（`Proximal_Slim` と `Palm_Cover` を含む）、[親指回転版](ROTATING_THUMB.ja.md)の手のひらの部品とは混ぜられません。指の根元側2種と Enhanced 用の Top_Shell は、親指回転版のもの（`Finger_*_ball_x3`、`R-Top_Shell_pcbmount_thumb`）と同じ形です。
- 指先の部品と、指の部品の詳しい説明、必要なネジは[指のページ](FINGER.ja.md)にあります。指は4本分要ります。
- 座標は元の STL と同じです。

## 組み立て

Enhanced 用もオリジナル用も同じ順です。図は Enhanced 用で、オレンジがその手順で付ける部品です。計算で確かめた順で、配線と、`Hand_Plate` への指の入れ方は確かめていません。

<table>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_done.png" alt="1" width="100"></td>
<td valign="top">

**1.** 指を4本作ります。作り方は[指のページ](FINGER.ja.md#組み立て)にあります。

- **親指だけは、腹側のカバー `Finger_Palm_Cover_ball_x4` をまだ付けません。** 先に付けると、手のひらのカバーが入りません。

</td>
</tr>
<tr><td colspan="2">

**2.** 3本の指を `Hand_Plate` に、親指を `Wrist_Interface` に付けます。ねじは、頭が直径 5 mm、高さ 2 mm 以下のものを使います。座面が元より 1.45 mm 深く、その分ねじの先も奥へ入ります。先が何かに当たらないか、締める前に確かめてください。

</td></tr>
<tr>
<td width="470" align="center"><img src="images/assembly/fixed_1.png" alt="3" width="330"></td>
<td valign="top">

**3.** 手のひらのカバーを付けます。3本の指を伸ばし、親指を穴に通します。親指を手で曲げたり振ったりしながら、カバーを少し傾けて（最大約 12°）入れます。まっすぐ押すだけでは入りません。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/fixed_2.png" alt="4" width="330"></td>
<td valign="top">

**4.** 親指の腹側のカバーを付けます。親指を約 25° 曲げてカバーをはめ、M2 × 6 の1本で留めます。

</td>
</tr>
<tr><td colspan="2">

**5.** 手のひら基板を載せ（[ハードウェア編 6.](../electronics/README.ja.md#手全体の組み立て)）、`Top_Shell` を手の甲側からまっすぐかぶせて、元のネジで留めます。

</td></tr>
<tr><td colspan="2">

**6.** 電源を入れる前に、手でゆっくり全範囲を動かし、当たりがないか確かめます。

</td></tr>
</table>

## 手のひらの部品（`palm/`）

手のひらの部品は、Enhanced とオリジナルで形が違います。手に合ったフォルダの部品を4つとも使ってください。

| 手 | フォルダ | 元の部品 | 基板のネジ止め |
|---|---|---|---|
| AmazingHand Enhanced（STS3032） | [`palm/enhanced/`](palm/enhanced/) | ブランチ `Amazing-Hand-Enhanced` | 3か所（手首側の左右と、手先側の長穴） |
| オリジナルの AmazingHand（SCS0009） | [`palm/original/`](palm/original/) | main ブランチの `cad/` | 3か所（手首側の左右と、手先側の長穴） |

基板の載せ方とサーボケーブルの通し方は [ハードウェア編 6.](../electronics/README.ja.md#6-組み立て) にあります。

### AmazingHand Enhanced 用（`palm/enhanced/`）

- 指の付け根を、関節を中心にした球状のカバーで覆い、手のひらと手の甲のカバーをその近くまで伸ばしました。
- 手のひらのカバーは、曲げた指の近くまで届きます。手の甲のカバーとの合わせ目には段がありません。
- 基板の載せ方、サーボケーブルの溝、ピンや USB のための形は、前の形と同じです。

**動かせる範囲**（計算）

- **親指の曲げは 75° までにしてください。** 約 76° で指先が手のひらのカバーに当たります。前の形では約 78° でした。サンプルのプログラムはこの範囲を制限しないので、角度を大きくするときは気をつけてください。
- 片方だけを深く曲げた隣どうしの指を横に寄せると、早く当たります（例：中指を 80° 曲げ、薬指を 15° 曲げたとき、薬指を中指側へ振れるのは約 32° まで）。
- 親指の指先は人差し指の指先に触れられます。中指と薬指には届きません。

**実物で確かめること**

- 印刷の太りや支えの跡で、こすれないか。計算では、中指の球と `Hand_Plate`、親指の球と `Wrist_Interface` が約 0.3 mm、曲げた指と手のひら・手の甲のカバーが約 0.5〜0.7 mm まで近づきます。削るときは球ではなく、まわりの部品の側を軽く削ってください
- 部品の強さ（計算していません）

印刷の向きは[指のページの「印刷」](FINGER.ja.md#印刷)と同じ考え方です。

### オリジナルの AmazingHand 用（`palm/original/`）

基板は Enhanced と同じもので、留め方も同じです。基板の手首側の左右の耳を Top_Shell のネジではさみ、手先側の長穴を中指フレームのネジ（2.5 × 10）で共締めします。長穴は Enhanced とオリジナルのネジの位置をつないだもので、オリジナルではネジが長穴の片方の端に来ます。

形の考え方と[組み立ての順](#組み立て)は、Enhanced 用と同じです。違うのは次の点です。

- **指の開き**：オリジナルは Enhanced より指が開いています（中指 6°、薬指 13.5°）。手のひらと手の甲のカバーを、その開きに合わせた形にし、手首側を 5 mm 短くしました。
- **動かせる範囲**（計算）：人差し指、中指、薬指は、元の範囲で手のひらの部品に当たらないはずです。**親指の曲げは 75° までにしてください。** 約 76° で指先が手のひらのカバーに当たります。前の形では約 78° でした。隣どうしの指を両方とも横に寄せると当たります（伸ばしたままなら、両方を約 8〜10° ずつ寄せた所まで）。
- **狭い所**（計算）：親指の付け根は `Wrist_Interface` と手のひらのカバーに約 0.3 mm、指の球は `Hand_Plate` に約 0.4〜0.5 mm、曲げた指は手のひらと手の甲のカバーに約 0.5〜0.7 mm まで近づきます。
- **まだ確かめていないこと**：部品の強さ、配線、`Hand_Plate` への指の入れ方。

## ライセンス

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。
Pollen Robotics の AmazingHand（CC BY 4.0）を改変しています：Enhanced 用の手のひらの部品はブランチ `Amazing-Hand-Enhanced` から、オリジナル用の手のひらの部品と `Proximal`、`Distal` は main ブランチの `cad/` から（オリジナル用のカバー2つは、Enhanced 用のカバーから作りました）。

---

[← メカ](README.ja.md)
