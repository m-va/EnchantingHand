[English](FIXED_THUMB.md) | 日本語　[← メカ](README.ja.md)

# 親指固定版：3D プリント部品

<a href="https://m-va.github.io/EnchantingHand/?v=fixed&lang=ja"><img src="images/hand_fixed_thumb.png" alt="親指固定版の完成イメージ" width="240"></a>

[3D で動かす](https://m-va.github.io/EnchantingHand/?v=fixed&lang=ja)

**AmazingHand Enhanced** と **オリジナルの AmazingHand** 用の印刷部品です。Enhanced 用は、2027年1月1日に形を大きく変えました。4本とも同じ指で、付け根に球状のカバーが付きます。**新しい Enhanced 用の部品は計算で確かめただけで、まだ印刷も組み立てもしていません。** 前の形の部品は[変更前のページ](https://github.com/m-va/EnchantingHand/blob/e132902/mechanical/FIXED_THUMB.ja.md)にあります。

オリジナル用は、手のひらの部品3つと、人差し指・親指用の細い指です。触覚センサ付きの指先は両方共通です。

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
<tr><th colspan="5" align="left">AmazingHand Enhanced 用の指の根元側（<code>finger/</code>）</th></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Proximal.png" width="130" alt="Finger_Proximal_ball_x4"></td><td><a href="finger/Finger_Proximal_ball_x4.stl"><code>finger/Finger_Proximal_ball_x4.stl</code></a></td><td><code>Proximal</code> + <code>Proximal_Shell</code></td><td>4</td><td>指の根元側。付け根が球状。4本とも同じ</td></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Palm_Cover.png" width="130" alt="Finger_Palm_Cover_ball_x4"></td><td><a href="finger/Finger_Palm_Cover_ball_x4.stl"><code>finger/Finger_Palm_Cover_ball_x4.stl</code></a></td><td><code>Proximal_Shell</code></td><td>4</td><td>腹側のカバー。4本とも同じ</td></tr>
<tr><th colspan="5" align="left">手のひら：オリジナルの AmazingHand 用（<code>palm/original/</code>）</th></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Hand_Plate.png" width="160" alt="Hand_Plate（オリジナル用）"></td><td><a href="palm/original/R-Hand_Plate_pcb.stl"><code>palm/original/R-Hand_Plate_pcb.stl</code></a></td><td><code>R-Hand_Plate</code></td><td>1</td><td>上面にサーボケーブル用の溝を3本（オリジナルのサーボの位置に合わせたもの）</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Top_Shell.png" width="160" alt="Top_Shell（オリジナル用）"></td><td><a href="palm/original/R-Top_Shell_pcbmount.stl"><code>palm/original/R-Top_Shell_pcbmount.stl</code></a></td><td><code>R-Top_Shell</code></td><td>1</td><td>手首側の2つのネジボスを短くし、基板の耳をはさむようにした。手首側の壁に Teensy の micro-USB 用の切り欠き。甲の面を滑らかな曲面に作り直し、指側を低くした（下記）</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Wrist_Interface.png" width="160" alt="Wrist_Interface（オリジナル用）"></td><td><a href="palm/original/R-Wrist_Interface_pcb.stl"><code>palm/original/R-Wrist_Interface_pcb.stl</code></a></td><td><code>R-Wrist_Interface</code></td><td>1</td><td>Teensy のピン列と USB-C の固定脚の下を、大きくくぼませた（ピンヘッダのピンを切らなくてよい）</td></tr>
<tr><th colspan="5" align="left">オリジナルの AmazingHand 用の指の根元側（<code>finger/</code>）</th></tr>
<tr><td width="170" align="center"><img src="images/thumb_Proximal_Slim.png" width="160" alt="Proximal_Slim"></td><td><a href="finger/Proximal_Slim.stl"><code>finger/Proximal_Slim.stl</code></a></td><td><code>Proximal</code> + <code>Proximal_Shell</code></td><td>2</td><td>断面を丸くした細い指の根元側</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Palm_Cover.png" width="160" alt="Palm_Cover"></td><td><a href="finger/Palm_Cover.stl"><code>finger/Palm_Cover.stl</code></a></td><td><code>Proximal_Shell</code></td><td>2</td><td>腹側のカバー。<b>TPU 推奨</b></td></tr>
<tr><th colspan="5" align="left">指先（<code>finger/</code>、Enhanced・オリジナル共通）</th></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_S2015.png" width="160" alt="Fingertip_S2015"></td><td><a href="finger/Fingertip_S2015.stl"><code>finger/Fingertip_S2015.stl</code></a></td><td><code>Distal</code> + <code>Distal_Shell</code></td><td>Enhanced は4、オリジナルは2</td><td>Paxini のセンサを付ける指先（GEN4 DP-S2015-Elite または GEN3 の 15 mm 指先センサ）</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_Cover_S2015.png" width="160" alt="Fingertip_Cover_S2015"></td><td><a href="finger/Fingertip_Cover_S2015.stl"><code>finger/Fingertip_Cover_S2015.stl</code></a></td><td><code>Distal_Shell</code></td><td>Enhanced は4、オリジナルは2</td><td>指先の腹側のカバー（プラグの部屋のふた）</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Dummy_S2015_TPU.png" width="160" alt="Dummy_S2015_TPU"></td><td><a href="finger/Dummy_S2015_TPU.stl"><code>finger/Dummy_S2015_TPU.stl</code></a></td><td>（センサ）</td><td>必要数</td><td>センサのない指用のパッド（センサと同じ大きさ）。<b>TPU 推奨</b></td></tr>
</table>

- **Enhanced 用の手のひら4つと指の根元側2種は、必ず組で使ってください。** 2027年1月1日より前の部品、[親指回転版](ROTATING_THUMB.ja.md)の手のひらの部品、`Proximal_Slim` とは混ぜられません。指の根元側2種と Top_Shell は、親指回転版のもの（`Finger_*_ball_x3`、`R-Top_Shell_pcbmount_thumb`）と同じ形です。
- オリジナル用の手のひらの部品：変更した所をオレンジで示しています（Top_Shell は全体を作り直したので、色分けしていません）。材料・印刷の向き・設定は元の部品に合わせてください。
- 指の部品：Enhanced は4組、オリジナルはセンサを付ける指1本につき1組（人差し指と親指で2組）。根元側、`Fingertip_S2015`、`Fingertip_Cover_S2015` は PLA または PETG。Enhanced 用の `Finger_Palm_Cover_ball_x4` も PLA か PETG を想定しています。オリジナル用の `Palm_Cover` とダミーのパッドは、腹側と指先が柔らかくなるよう **TPU（95A）推奨**。センサを付けない細い指には、センサの代わりにダミーのパッドを付けます。
- 座標は元の STL と同じです。

## 手のひらの部品（`palm/`）

手のひらの部品は、Enhanced とオリジナルで形が違います。手に合ったフォルダの部品を全部使ってください（Enhanced は4つ、オリジナルは3つ）。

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

`Palm_Shell` は元の部品のまま使います。

#### Top_Shell を滑らかな曲面にした

![元の Top_Shell と、このリポジトリの Top_Shell（オリジナル用）](images/palm_orig_Top_Shell_smooth.png)

手の甲を、手首側から指側へなだらかに下がる一つながりの曲面にしました。

- **指側**：前の縁は中央で元より約 6.5 mm 低く、手の甲が指に近づきます。
- **内側**：屋根のたわみを抑えるリブを入れました。
- ネジの位置と長さは元と同じです。
- 甲の面をきれいに出すには、甲を上にして印刷し、内側にサポートを付けます。サーボとのすき間は 0.3 mm ほどなので、当たるときはその部分を軽く削ってください。

## 細い指と触覚センサ付きの指先（`finger/`）

AmazingHand の指を細い丸い指（幅 16.2 × 高さ 18.3 mm。元は 23.8 × 24.3 mm）にして、指先に
**Paxini PX6AX GEN4 DP-S2015-Elite**（または **PX6AX-GEN3 の 15 mm 指先センサ**）を付けるための部品です。
`Link`、`Gimbal`、軸やピンなど、ほかの部品は元のままです。

根元側は手によって違います。Enhanced では `Finger_Proximal_ball_x4` と `Finger_Palm_Cover_ball_x4`（付け根が球状）、オリジナルでは `Proximal_Slim` と `Palm_Cover` を使います。指先は共通です。以下の図と説明の根元側は `Proximal_Slim` と `Palm_Cover` のものですが、指の中のケーブルの通し方とネジは、球状のものも同じです。

![組み立てた指](images/finger_assembled.png)

以下、指を根元側から見て、センサケーブルが通る側を「ケーブル側」、その反対を「反対側」と呼びます。

### Proximal_Slim（指の根元側）

![Proximal_Slim](images/finger_Proximal_Slim.png)

- 元の `Proximal` を、断面が角の丸い形になるように整えたものです。軸穴の位置は元のままです。
- 腹側は `Palm_Cover` でふさぎます。
- センサケーブルの通り道：
  - 指の付け根（MCP 関節）では、ケーブルは指のケーブル側の外を、MCP の軸の高さで通ります。軸の高さを通るので、指を曲げても長さがほとんど変わりません。外に出た部分は、側面のふくらみ（付け根のカバー）で隠しています。
  - 指の中では、ケーブル側の壁にある、幅 2.3 mm で一定の溝（下向きに開いています）にケーブルを押し込み、`Palm_Cover` の突起で下から押さえて固定します。溝はほぼまっすぐで、ゆるやかに1回だけ曲がります。横方向は `Proximal` の溝だけで押さえるので、`Palm_Cover` が少し横にずれても外れません。
  - そこから PIP 関節の軸のすぐ下を通って、指先に入ります。指を曲げたときに長さが変わる分は、指先の中の空洞でケーブルがたわんで逃げます。

![ケーブルの通り道（指の中央で切って、ケーブル側から見たもの。赤がケーブル。たわみは計算した形）](images/finger_cable_route.png)

### Palm_Cover（腹側のカバー）

![Palm_Cover](images/finger_Palm_Cover.png)

- `Proximal_Shell` の代わりに、腹側だけを覆うカバーです。
- 指の腹側が柔らかく滑りにくくなるよう、**TPU（95A）推奨**です。PLA や PETG でも使えます。TPU の場合は、ネジの頭が沈み込まないよう締めすぎないでください。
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
- 付け方は `Palm_Cover` と同じで、ケーブル側を **M1.4 × 3 なべタッピングネジ 1 本**（センサと同じネジ）で留めます。
- `Fingertip_S2015` と `Fingertip_Cover_S2015`、`Proximal_Slim` と `Palm_Cover` は、それぞれ同じ版どうしで使ってください。2026-12-24 に形とネジの位置を変えたので、それより前に印刷したものとは組み合わせられません。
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
| M2 × 6 なべタッピングネジ | 1 | `Palm_Cover` の固定 |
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

**4.** 元の手順どおり、指先と `Proximal_Slim`、Link、Gimbal を軸とピンで組みます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_5.png" alt="5" width="131"></td>
<td valign="top">

**5.** ケーブルを PIP のシャフトの下（①）から `Proximal_Slim` の中に入れ、ケーブル側の壁の溝（②）に押し込みます。

- **指をいちばん反らせた状態で**、指先側のケーブルが軽く張るようにしてから固定します。こうすると、曲げたときの余りが指先の空洞に行きます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_6.png" alt="6" width="228"></td>
<td valign="top">

**6.** `Palm_Cover` を付けて、M2 × 6 で1か所を留めます（カバーの突起がケーブルを溝へ押さえます）。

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
- 関節のすき間（指先と `Proximal_Slim` の間は、狭い所で約 0.25 mm）で、印刷後に引っかからないか
- カバーの爪が印刷で折れないか、はめたあとガタつかないか。TPU の `Palm_Cover` が外れないか
- サーボロッドのボールジョイントの寸法（仮定して設計しています）
- オリジナルの手で、親指の付け根まわりが手のひらの部品に当たらないか（未確認）
- 印刷の向き（未確認です。サポートを付けて印刷してください）

センサの 3D モデル（Paxini のデータ）は含めていません。指先の STL には、センサの形に合わせた取付部があります。

## ライセンス

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。
Pollen Robotics の AmazingHand（CC BY 4.0）を改変しています：Enhanced 用の手のひらの部品はブランチ `Amazing-Hand-Enhanced` から、オリジナル用の手のひらの部品と `Proximal`、`Distal` は main ブランチの `cad/` から。

---

[← メカ](README.ja.md)
