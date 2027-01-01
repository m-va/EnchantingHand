[English](FIXED_THUMB.md) | 日本語　[← メカ](README.ja.md)

# 親指固定版：3D プリント部品

<a href="https://m-va.github.io/EnchantingHand/?v=fixed&lang=ja"><img src="images/hand_fixed_thumb.png" alt="親指固定版の完成イメージ" width="240"></a>

[3D で動かす](https://m-va.github.io/EnchantingHand/?v=fixed&lang=ja)

**AmazingHand Enhanced** と **オリジナルの AmazingHand** 用の印刷部品です。2027年1月1日に、両方とも形を大きく変えました。4本とも同じ指で、付け根に球状のカバーが付きます。指の部品は両方共通で、手のひらの部品4つだけが違います。

**新しい部品は計算で確かめただけで、まだ印刷も組み立てもしていません。** 前の形の部品は、変更前のページにあります（[Enhanced 用](https://github.com/m-va/EnchantingHand/blob/e132902/mechanical/FIXED_THUMB.ja.md)、[オリジナル用](https://github.com/m-va/EnchantingHand/blob/f4dbb15/mechanical/FIXED_THUMB.ja.md)）。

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
<tr><th colspan="5" align="left">指先（<code>finger/</code>、Enhanced・オリジナル共通）</th></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_S2015.png" width="160" alt="Fingertip_S2015"></td><td><a href="finger/Fingertip_S2015.stl"><code>finger/Fingertip_S2015.stl</code></a></td><td><code>Distal</code> + <code>Distal_Shell</code></td><td>4</td><td>Paxini のセンサを付ける指先（GEN4 DP-S2015-Elite または GEN3 の 15 mm 指先センサ）</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_Cover_S2015.png" width="160" alt="Fingertip_Cover_S2015"></td><td><a href="finger/Fingertip_Cover_S2015.stl"><code>finger/Fingertip_Cover_S2015.stl</code></a></td><td><code>Distal_Shell</code></td><td>4</td><td>指先の腹側のカバー（プラグの部屋のふた）</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Dummy_S2015_TPU.png" width="160" alt="Dummy_S2015_TPU"></td><td><a href="finger/Dummy_S2015_TPU.stl"><code>finger/Dummy_S2015_TPU.stl</code></a></td><td>（センサ）</td><td>必要数</td><td>センサのない指用のパッド（センサと同じ大きさ）。<b>TPU 推奨</b></td></tr>
</table>

- **同じフォルダの手のひら4つと、指の根元側2種は、必ず組で使ってください。** Enhanced 用とオリジナル用の手のひらの部品、2027年1月1日より前の部品（`Proximal_Slim` と `Palm_Cover` を含む）、[親指回転版](ROTATING_THUMB.ja.md)の手のひらの部品とは混ぜられません。指の根元側2種と Enhanced 用の Top_Shell は、親指回転版のもの（`Finger_*_ball_x3`、`R-Top_Shell_pcbmount_thumb`）と同じ形です。
- 指の部品は4組要ります。根元側2種、`Fingertip_S2015`、`Fingertip_Cover_S2015` は PLA または PETG を想定しています。ダミーのパッドは、指先が柔らかくなるよう **TPU（95A）推奨**です。センサを付けない指には、センサの代わりにダミーのパッドを付けます。
- 座標は元の STL と同じです。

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

**組み立て**（計算で確かめた順。配線と、`Hand_Plate` への指の入れ方は確かめていません）

1. 4本とも同じ指を組みます（[組み立て](#組み立て)）。**親指だけは、腹側のカバー `Finger_Palm_Cover_ball_x4` をまだ付けません。** 先に付けると、手のひらのカバーが入りません。
2. 指を `Hand_Plate` に、親指を `Wrist_Interface` に付けます。ねじは、頭が直径 5 mm、高さ 2 mm 以下のものを使います。座面が元より 1.45 mm 深く、その分ねじの先も奥へ入ります。先が何かに当たらないか、締める前に確かめてください。
3. 次の図のように、手のひらのカバー、親指の腹側のカバーの順に付けます。図のオレンジが、その手順で付ける部品です。

<table>
<tr>
<td width="470" align="center"><img src="images/assembly/fixed_1.png" alt="1" width="330"></td>
<td valign="top">

**手のひらのカバー**：3本の指を伸ばし、親指を穴に通します。親指を手で曲げたり振ったりしながら、カバーを少し傾けて（最大約 12°）入れます。まっすぐ押すだけでは入りません。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/fixed_2.png" alt="2" width="330"></td>
<td valign="top">

**親指の腹側のカバー**：親指を約 25° 曲げてカバーをはめ、M2 × 6 の1本で留めます。

</td>
</tr>
</table>

4. 基板を載せ（[ハードウェア編 6.](../electronics/README.ja.md#6-組み立て)）、`Top_Shell` を手の甲側からまっすぐかぶせて、元のネジで留めます。
5. 電源を入れる前に、手でゆっくり全範囲を動かし、当たりがないか確かめます。

**実物で確かめること**

- 印刷の太りや支えの跡で、こすれないか。計算では、中指の球と `Hand_Plate`、親指の球と `Wrist_Interface` が約 0.3 mm、曲げた指と手のひら・手の甲のカバーが約 0.5〜0.7 mm まで近づきます。削るときは球ではなく、まわりの部品の側を軽く削ってください
- 部品の強さ（計算していません）

印刷の向きは[親指回転版の「印刷」](ROTATING_THUMB.ja.md#印刷)と同じ考え方です。

### オリジナルの AmazingHand 用（`palm/original/`）

基板は Enhanced と同じもので、留め方も同じです。基板の手首側の左右の耳を Top_Shell のネジではさみ、手先側の長穴を中指フレームのネジ（2.5 × 10）で共締めします。長穴は Enhanced とオリジナルのネジの位置をつないだもので、オリジナルではネジが長穴の片方の端に来ます。

形の考え方と[組み立ての順](#amazinghand-enhanced-用palmenhanced)は、Enhanced 用と同じです。違うのは次の点です。

- **指の開き**：オリジナルは Enhanced より指が開いています（中指 6°、薬指 13.5°）。手のひらと手の甲のカバーを、その開きに合わせた形にし、手首側を 5 mm 短くしました。
- **動かせる範囲**（計算）：人差し指、中指、薬指は、元の範囲で手のひらの部品に当たらないはずです。**親指の曲げは 75° までにしてください。** 約 76° で指先が手のひらのカバーに当たります。前の形では約 78° でした。隣どうしの指を両方とも横に寄せると当たります（伸ばしたままなら、両方を約 8〜10° ずつ寄せた所まで）。
- **狭い所**（計算）：親指の付け根は `Wrist_Interface` と手のひらのカバーに約 0.3 mm、指の球は `Hand_Plate` に約 0.4〜0.5 mm、曲げた指は手のひらと手の甲のカバーに約 0.5〜0.7 mm まで近づきます。
- **まだ確かめていないこと**：部品の強さ、配線、`Hand_Plate` への指の入れ方。

## 細い指と触覚センサ付きの指先（`finger/`）

AmazingHand の指を細い丸い指（幅 16.2 × 高さ 18.3 mm。元は 23.8 × 24.3 mm）にして、指先に
**Paxini PX6AX GEN4 DP-S2015-Elite**（または **PX6AX-GEN3 の 15 mm 指先センサ**）を付けるための部品です。
`Link`、`Gimbal`、軸やピンなど、ほかの部品は元のままです。

根元側には `Finger_Proximal_ball_x4` と `Finger_Palm_Cover_ball_x4`（付け根が球状）を使います。以下の図の根元側は、前の形の `Proximal_Slim` と `Palm_Cover` のものですが、指の中のケーブルの通し方とネジは、球状のものも同じです。

![組み立てた指](images/finger_assembled.png)

以下、指を根元側から見て、センサケーブルが通る側を「ケーブル側」、その反対を「反対側」と呼びます。

### Finger_Proximal_ball_x4（指の根元側）

![指の根元側（図は前の形の Proximal_Slim）](images/finger_Proximal_Slim.png)

- 元の `Proximal` を、断面が角の丸い形になるように整えたものです。軸穴の位置は元のままです。
- 腹側は `Finger_Palm_Cover_ball_x4` でふさぎます。
- センサケーブルの通り道：
  - 指の付け根（MCP 関節）では、ケーブルは指のケーブル側の外を、MCP の軸の高さで通ります。軸の高さを通るので、指を曲げても長さがほとんど変わりません。外に出た部分は、側面のふくらみ（付け根のカバー）で隠しています。
  - 指の中では、ケーブル側の壁にある、幅 2.3 mm で一定の溝（下向きに開いています）にケーブルを押し込み、腹側のカバーの突起で下から押さえて固定します。溝はほぼまっすぐで、ゆるやかに1回だけ曲がります。横方向は根元側の溝だけで押さえるので、カバーが少し横にずれても外れません。
  - そこから PIP 関節の軸のすぐ下を通って、指先に入ります。指を曲げたときに長さが変わる分は、指先の中の空洞でケーブルがたわんで逃げます。

![ケーブルの通り道（指の中央で切って、ケーブル側から見たもの。赤がケーブル。たわみは計算した形）](images/finger_cable_route.png)

### Finger_Palm_Cover_ball_x4（腹側のカバー）

![腹側のカバー（図は前の形の Palm_Cover）](images/finger_Palm_Cover.png)

- `Proximal_Shell` の代わりに、腹側だけを覆うカバーです。
- PLA または PETG を想定しています。
- 反対側は爪を壁の溝に引っ掛け、ケーブル側は **M2 × 6 なべタッピングネジ 1 本**で留めます。
- 根元側の端から、ケーブル側へ腕が張り出していて、付け根のカバーの下をふさぎます。
- 付け方：ケーブル側を下げて少し傾け、反対側の爪を壁の溝に差し込み、ケーブル側を持ち上げて閉じて、ネジで留めます。

### Fingertip_S2015（指先）

![Fingertip_S2015](images/finger_Fingertip_S2015.png)

- 元の `Distal`（骨）と `Distal_Shell`（カバー）を1部品にまとめ、センサを付けられるようにしたものです。
- センサは腹側からはめ、背面から **M1.4 × 3 なべタッピングネジ 4 本** で留めます。
- センサは指先の外形から少し出ているので、物に最初に当たるのはセンサです。
- **GEN4 と GEN3 のどちらも付けられます。** 確認したのは取付の形だけです。GEN3 が手のひら基板とファームウェアで動くかは確認していません。
- 中は空洞で、指を曲げたときのケーブルのたわみをここで逃がします。空洞は、関節側からプラグまで段差のない1本の通り道です。

### Fingertip_Cover_S2015（指先の腹側のカバー）

![Fingertip_Cover_S2015](images/finger_Fingertip_Cover_S2015.png)

- 指先の腹側を覆い、プラグとケーブルの部屋をふさぐカバーです。
- 付け方は根元側の腹側のカバーと同じで、ケーブル側を **M1.4 × 3 なべタッピングネジ 1 本**（センサと同じネジ）で留めます。
- `Fingertip_S2015` と `Fingertip_Cover_S2015` は、同じ版どうしで使ってください。2026-12-24 に形とネジの位置を変えたので、それより前に印刷したものとは組み合わせられません。
- PLA または PETG。平らな面をベッドに置いて印刷します。サポートは要りません。

### Dummy_S2015_TPU（センサのない指用のパッド）

![Dummy_S2015_TPU](images/finger_Dummy_S2015_TPU.png)

![指先に付けたところ](images/finger_dummy_on_tip.png)

- センサを付けない細い指で、センサの代わりに付けるパッドです。指の見た目がそろい、指先が柔らかくなります。
- 大きさはセンサとほぼ同じです。形は独自に作ったもので、センサの 3D モデルから取ったものではありません。
- 取付はセンサと同じで、背面から **M1.4 × 3 なべタッピングネジ 4 本** で留めます。ネジが効かない場合は接着してください。
- **TPU（95A）推奨**です。平らな背面をベッドに置いて印刷します。サポートは要りません。
- センサなしの指でも、指先のカバーは付けてください（指先の空洞をふさぐため）。

### 曲げたところ

![曲げたところ](images/finger_flexed.png)

PIP 関節の可動範囲は、少し反った位置（−6.5°）から 74° まで、元の指と同程度です。

### 必要なもの（指1本あたり）

| もの | 数 | 用途 |
|---|---|---|
| Paxini PX6AX GEN4 DP-S2015-Elite（または PX6AX-GEN3 の 15 mm 指先センサ。取付の形のみ対応） | 1 | 触覚センサ |
| DF53 ケーブル（センサ付属品または別売） | 1 | センサ → 手のひら基板 |
| M1.4 × 3 なべタッピングネジ | 4 + 1 | センサと指先のカバーの固定 |
| M2 × 6 なべタッピングネジ | 1 | `Finger_Palm_Cover_ball_x4` の固定 |
| （センサなしの指）`Dummy_S2015_TPU` + M1.4 × 3 なべタッピングネジ | 1 + 4 | センサとケーブルの代わり |
| 軸・ピン・Link・Gimbal | — | 元の AmazingHand と同じ |

### 組み立て


図のオレンジが、その手順で付ける部品です。青い矢印は動かす向きです。センサはダミーのパッドの形で、ケーブルとプラグは簡略な形で描いています。
手のひらの部品の組み立ては[ハードウェア編 6.](../electronics/README.ja.md#6-組み立て)にあります。

<table>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_1.png" alt="1" width="156"></td>
<td valign="top">

**1.** 指先のカバーを外した状態で、ケーブルのプラグをセンサにつなぎます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_2.png" alt="2" width="428"></td>
<td valign="top">

**2.** センサを腹側から指先にはめ、背面から M1.4 × 3 で4か所を留めます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_3.png" alt="3" width="348"></td>
<td valign="top">

**3.** ケーブルを根元側へ向けて指先の空洞に入れ、指先のカバーを付けて M1.4 × 3 で1か所を留めます。ケーブルをはさまないようにしてください。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_4.png" alt="4" width="265"></td>
<td valign="top">

**4.** 元の手順どおり、指先と `Finger_Proximal_ball_x4`、Link、Gimbal を軸とピンで組みます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_5.png" alt="5" width="131"></td>
<td valign="top">

**5.** ケーブルを PIP のシャフトの下（①）から `Finger_Proximal_ball_x4` の中に入れ、ケーブル側の壁の溝（②）に押し込みます。

- **指をいちばん反らせた状態で**、指先側のケーブルが軽く張るようにしてから固定します。こうすると、曲げたときの余りが指先の空洞に行きます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_6.png" alt="6" width="228"></td>
<td valign="top">

**6.** `Finger_Palm_Cover_ball_x4` を付けて、M2 × 6 で1か所を留めます（カバーの突起がケーブルを溝へ押さえます）。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_7.png" alt="7" width="99"></td>
<td valign="top">

**7.** 根元側に出たケーブルを付け根のカバーの中に通し、手のひらへ通します。付属のケーブルは基板まで届かないので、継ぎ足します（[ハードウェア編](../electronics/README.ja.md#センサケーブルの延長継ぎ足し)）。

</td>
</tr>
</table>

### 実物で確かめること

- ケーブルとプラグが収まるか。固定部でケーブルが滑らず、傷まないか。指を曲げたときに、指先の空洞でケーブルがきれいにたわむか
- ネジの長さが合うか
- 関節のすき間（指先と根元側の間は、狭い所で約 0.25 mm）で、印刷後に引っかからないか
- カバーの爪が印刷で折れないか、はめたあとガタつかないか
- サーボロッドのボールジョイントの寸法（仮定して設計しています）
- 印刷の向き（未確認です。サポートを付けて印刷してください）

センサの 3D モデル（Paxini のデータ）は含めていません。指先の STL には、センサの形に合わせた取付部があります。

## ライセンス

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。
Pollen Robotics の AmazingHand（CC BY 4.0）を改変しています：Enhanced 用の手のひらの部品はブランチ `Amazing-Hand-Enhanced` から、オリジナル用の手のひらの部品と `Proximal`、`Distal` は main ブランチの `cad/` から（オリジナル用のカバー2つは、Enhanced 用のカバーから作りました）。

---

[← メカ](README.ja.md)
