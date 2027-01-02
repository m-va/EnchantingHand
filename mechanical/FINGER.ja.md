[English](FINGER.md) | 日本語　[← メカ](README.ja.md)

# 指：部品と組み立て

<img src="images/assembly/finger_done.png" alt="指の完成図" width="130">

[親指固定版](FIXED_THUMB.ja.md)と[親指回転版](ROTATING_THUMB.ja.md)で共通の指です。

AmazingHand の指を細い丸い指（幅 16.2 × 高さ 18.3 mm。元は 23.8 × 24.3 mm）にして、指先に
**Paxini PX6AX GEN4 DP-S2015-Elite**（または **PX6AX-GEN3 の 15 mm 指先センサ**）を付けるための部品です。
`Link`、`Gimbal`、軸やピンなど、ほかの部品は元のままです。

## 作る本数と部品

| 版 | 指 | 本数 | 根元側の部品 |
|---|---|---|---|
| [親指固定版](FIXED_THUMB.ja.md)（Enhanced、オリジナル） | 4本とも | 4 | `Finger_Proximal_ball_x4`、`Finger_Palm_Cover_ball_x4` |
| [親指回転版](ROTATING_THUMB.ja.md) | 人差し指、中指、薬指 | 3 | `Finger_Proximal_ball_x3`、`Finger_Palm_Cover_ball_x3`（`_x4` と同じ形） |
| | 親指 | 1 | `Thumb_Proximal_Short`、`Thumb_Palm_Cover_Short`、`Thumb_Link_Short`（20 mm 短い） |

指先の部品は、どの指も同じです。以下の説明と図は `_x4` の名前で書いています。親指回転版では、表の部品に読み替えてください。

## STL ファイル（`finger/`）

<table>
<tr><th width="170"></th><th>ファイル</th><th>置き換える元の部品</th><th>数</th><th>変更点</th></tr>
<tr><th colspan="5" align="left">指の根元側（<code>finger/</code>、Enhanced・オリジナル共通）</th></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Proximal.png" width="130" alt="Finger_Proximal_ball_x4"></td><td><a href="finger/Finger_Proximal_ball_x4.stl"><code>finger/Finger_Proximal_ball_x4.stl</code></a></td><td><code>Proximal</code> + <code>Proximal_Shell</code></td><td>4</td><td>指の根元側。付け根が球状。4本とも同じ</td></tr>
<tr><td width="170" align="center"><img src="images/ball_Finger_Palm_Cover.png" width="130" alt="Finger_Palm_Cover_ball_x4"></td><td><a href="finger/Finger_Palm_Cover_ball_x4.stl"><code>finger/Finger_Palm_Cover_ball_x4.stl</code></a></td><td><code>Proximal_Shell</code></td><td>4</td><td>腹側のカバー。4本とも同じ</td></tr>
<tr><th colspan="5" align="left">指先（<code>finger/</code>、Enhanced・オリジナル共通）</th></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_S2015.png" width="160" alt="Fingertip_S2015"></td><td><a href="finger/Fingertip_S2015.stl"><code>finger/Fingertip_S2015.stl</code></a></td><td><code>Distal</code> + <code>Distal_Shell</code></td><td>4</td><td>Paxini のセンサを付ける指先（GEN4 DP-S2015-Elite または GEN3 の 15 mm 指先センサ）</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_Cover_S2015.png" width="160" alt="Fingertip_Cover_S2015"></td><td><a href="finger/Fingertip_Cover_S2015.stl"><code>finger/Fingertip_Cover_S2015.stl</code></a></td><td><code>Distal_Shell</code></td><td>4</td><td>指先の腹側のカバー（プラグの部屋のふた）</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Dummy_S2015_TPU.png" width="160" alt="Dummy_S2015_TPU"></td><td><a href="finger/Dummy_S2015_TPU.stl"><code>finger/Dummy_S2015_TPU.stl</code></a></td><td>（センサ）</td><td>必要数</td><td>センサのない指用のパッド（センサと同じ大きさ）。<b>TPU 推奨</b></td></tr>
</table>

- 根元側2種、`Fingertip_S2015`、`Fingertip_Cover_S2015` は PLA または PETG を想定しています。ダミーのパッドは、指先が柔らかくなるよう **TPU（95A）推奨**です。
- 親指回転版の根元側の STL は [`rotating_thumb/`](ROTATING_THUMB.ja.md#stl-ファイルrotating_thumb) にあります。

### 印刷

- 指の根元側とそのカバーは、指先側を下に立てる向きが、支えの要る面がいちばん少なくなります（計算）。球の広がりの下に支えを付けてください。
- カバーには壁の薄い所があります。支えはゆっくり外してください。

## 必要なもの（指1本あたり）

| もの | 数 | 用途 |
|---|---|---|
| Paxini PX6AX GEN4 DP-S2015-Elite（または PX6AX-GEN3 の 15 mm 指先センサ。取付の形のみ対応） | 1 | 触覚センサ |
| DF53 ケーブル（センサ付属品または別売） | 1 | センサ → 手のひら基板 |
| M1.4 × 3 なべタッピングネジ | 4 + 1 | センサと指先のカバーの固定 |
| M2 × 6 なべタッピングネジ | 1 | `Finger_Palm_Cover_ball_x4` の固定 |
| （センサなしの指）`Dummy_S2015_TPU` + M1.4 × 3 なべタッピングネジ | 1 + 4 | センサとケーブルの代わり |
| 軸・ピン・Link・Gimbal | — | 元の AmazingHand と同じ |

## 組み立て

図のオレンジが、その手順で付ける部品です。青い矢印は動かす向きです。センサはダミーのパッドの形で、ケーブルとプラグは簡略な形で描いています。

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
<td width="470" align="center"><img src="images/assembly/finger_4.png" alt="4" width="329"></td>
<td valign="top">

**4.** AmazingHand の公式の手順（[Enhanced](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced)、[オリジナル](https://github.com/pollen-robotics/AmazingHand)）どおり、指先と `Finger_Proximal_ball_x4`、Link、Gimbal を軸とピンで組みます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_5.png" alt="5" width="161"></td>
<td valign="top">

**5.** ケーブルを PIP のシャフトの下（①）から `Finger_Proximal_ball_x4` の中に入れ、ケーブル側の壁の溝（②）に押し込みます。

- **指をいちばん反らせた状態で**、指先側のケーブルが軽く張るようにしてから固定します。こうすると、曲げたときの余りが指先の空洞に行きます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_6.png" alt="6" width="341"></td>
<td valign="top">

**6.** `Finger_Palm_Cover_ball_x4` を付けて、M2 × 6 で1か所を留めます（カバーの突起がケーブルを溝へ押さえます）。

- **親指固定版の親指だけは、ここではカバーを付けません。** 手のひらのカバーを通したあとで付けます（[親指固定版の組み立て](FIXED_THUMB.ja.md#組み立て)）。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_done.png" alt="7" width="130"></td>
<td valign="top">

**7.** 公式の手順どおり、`Finger_Frame` にサーボ2個と指を付け、ロッドでつなぎます。

- 親指回転版の親指では、ここは飛ばします。サーボは専用の枠に付けます（[親指回転版の組み立て](ROTATING_THUMB.ja.md#組み立て)）。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_7.png" alt="8" width="99"></td>
<td valign="top">

**8.** 根元側に出たケーブルを付け根のカバーの中に通し、手のひらへ通します。付属のケーブルは基板まで届かないので、継ぎ足します（[電気のページ](../electronics/README.ja.md#センサケーブルの延長継ぎ足し)）。

</td>
</tr>
</table>

## 部品の説明

![組み立てた指](images/finger_assembled.png)

以下、指を根元側から見て、センサケーブルが通る側を「ケーブル側」、その反対を「反対側」と呼びます。

### Finger_Proximal_ball_x4（指の根元側）

![指の根元側](images/finger_Proximal_ball.png)

- 元の `Proximal` を、断面が角の丸い形になるように整えたものです。軸穴の位置は元のままです。
- 腹側は `Finger_Palm_Cover_ball_x4` でふさぎます。
- センサケーブルの通り道：
  - 指の付け根（MCP 関節）では、ケーブルは指のケーブル側の外を、MCP の軸の高さで通ります。軸の高さを通るので、指を曲げても長さがほとんど変わりません。外に出た部分は、側面のふくらみ（付け根のカバー）で隠しています。
  - 指の中では、ケーブル側の壁にある、幅 2.3 mm で一定の溝（下向きに開いています）にケーブルを押し込み、腹側のカバーの突起で下から押さえて固定します。溝はほぼまっすぐで、ゆるやかに1回だけ曲がります。横方向は根元側の溝だけで押さえるので、カバーが少し横にずれても外れません。
  - そこから PIP 関節の軸のすぐ下を通って、指先に入ります。指を曲げたときに長さが変わる分は、指先の中の空洞でケーブルがたわんで逃げます。

![ケーブルの通り道（指の中央で切って、ケーブル側から見たもの。赤がケーブル。たわみは計算した形）](images/finger_cable_route.png)

### Finger_Palm_Cover_ball_x4（腹側のカバー）

![腹側のカバー](images/finger_Palm_Cover_ball.png)

- `Proximal_Shell` の代わりに、腹側だけを覆うカバーです。
- PLA または PETG を想定しています。
- 反対側は爪を壁の溝に引っ掛け、ケーブル側は **M2 × 6 なべタッピングネジ 1 本**で留めます。
- 根元側は球状に広がっていて、付け根の腹側を覆います。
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

## 実物で確かめること

- ケーブルとプラグが収まるか。固定部でケーブルが滑らず、傷まないか。指を曲げたときに、指先の空洞でケーブルがきれいにたわむか
- ネジの長さが合うか
- 関節のすき間（指先と根元側の間は、狭い所で約 0.25 mm）で、印刷後に引っかからないか
- カバーの爪が印刷で折れないか、はめたあとガタつかないか
- サーボロッドのボールジョイントの寸法（仮定して設計しています）
- 印刷の向き（未確認です。サポートを付けて印刷してください）

センサの 3D モデル（Paxini のデータ）は含めていません。指先の STL には、センサの形に合わせた取付部があります。

## ライセンス

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。Pollen Robotics の [AmazingHand](https://github.com/pollen-robotics/AmazingHand)（CC BY 4.0）の `Proximal`、`Distal` と、そのカバーを改変しています。

---

[← メカ](README.ja.md)
