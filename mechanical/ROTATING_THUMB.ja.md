[English](ROTATING_THUMB.md) | 日本語　[← メカ](README.ja.md)

# 親指回転版（設計中）

<a href="https://m-va.github.io/EnchantingHand/?v=turn&lang=ja"><img src="images/hand_rotating_thumb.png" alt="親指回転版の完成イメージ" width="300"></a>

[3D で動かす](https://m-va.github.io/EnchantingHand/?v=turn&lang=ja)

AmazingHand Enhanced（右手）用に、親指が付け根から大きく回るようにした設計です。サーボは8個のままです。

> **形と動きは計算だけで確かめたもので、印刷も組み立てもしていません。** 部品の強さも、ブラケットのほかは調べていません。

## 動き

![手を開く、人差し指、中指、薬指へ](images/rotating_thumb_poses.png)

左から、手を開いたところ、親指を人差し指、中指、薬指へ近づけたところです。

- 親指のサーボ2個のうち1個が付け根の回転、もう1個が曲げを受け持ちます。横振りはありません。
- 付け根の回転は 0〜150° です。120° 以上では、親指の曲げを 50° までにしてください。
- 人差し指、中指、薬指の動きは、親指固定版とほぼ同じです。中指をいっぱいに曲げたまま薬指を中指側へ振るときだけ、少し早く当たります。

## しくみ

![カバーを外したところと、手の甲側](images/rotating_thumb_inside_back.png)

左はカバーを外したところ、右は手の甲側です。

- 親指のサーボ2個を1つの枠（`Thumb_Servo_Frame`）にまとめ、枠ごと回します。
- 回転用サーボの出力軸を手首の部品に固定し、反対側の端をベアリングで支えます。
- サーボとリンクは、親指と一緒に回るカバーで包みます。
- 3本の指の付け根にも、関節を中心にした球状のカバーを付けました。

## STL ファイル（`rotating_thumb/`）

| ファイル | 数 | 内容 |
|---|---|---|
| [`Index_Proximal_ball.stl`](rotating_thumb/Index_Proximal_ball.stl) | 1 | 人差し指の根元側。付け根が球状 |
| [`Index_Palm_Cover_ball.stl`](rotating_thumb/Index_Palm_Cover_ball.stl) | 1 | 人差し指の腹側のカバー |
| [`Middle_Ring_Proximal_ball_x2.stl`](rotating_thumb/Middle_Ring_Proximal_ball_x2.stl) | 2 | 中指と薬指の根元側。付け根が球状 |
| [`Middle_Ring_Palm_Cover_ball_x2.stl`](rotating_thumb/Middle_Ring_Palm_Cover_ball_x2.stl) | 2 | 中指と薬指の腹側のカバー |
| [`Thumb_Proximal_Short.stl`](rotating_thumb/Thumb_Proximal_Short.stl) | 1 | 親指の根元側。20 mm 短い |
| [`Thumb_Palm_Cover_Short.stl`](rotating_thumb/Thumb_Palm_Cover_Short.stl) | 1 | 親指の腹側のカバー |
| [`Thumb_Link_Short.stl`](rotating_thumb/Thumb_Link_Short.stl) | 1 | 親指の Link。20 mm 短い |
| [`Thumb_Servo_Frame.stl`](rotating_thumb/Thumb_Servo_Frame.stl) | 1 | 親指のサーボ2個を持ち、付け根で回る枠 |
| [`Thumb_Bearing_Bracket.stl`](rotating_thumb/Thumb_Bearing_Bracket.stl) | 1 | 回転軸の指先側をベアリングで支える |
| [`Thumb_Base_Cover_Palm.stl`](rotating_thumb/Thumb_Base_Cover_Palm.stl) | 1 | 親指の付け根カバー（手のひら側） |
| [`Thumb_Base_Cover_Back.stl`](rotating_thumb/Thumb_Base_Cover_Back.stl) | 1 | 親指の付け根カバー（手の甲側） |
| [`R-Hand_Plate_pcb_thumb.stl`](rotating_thumb/R-Hand_Plate_pcb_thumb.stl) | 1 | <code>R-Hand_Plate</code> の代わり |
| [`R-Wrist_Interface_pcb_thumb.stl`](rotating_thumb/R-Wrist_Interface_pcb_thumb.stl) | 1 | <code>R-Wrist_Interface</code> の代わり。親指の軸の固定部と一体 |
| [`R-Palm_Shell_thumb.stl`](rotating_thumb/R-Palm_Shell_thumb.stl) | 1 | <code>R-Palm_Shell</code> の代わり |
| [`R-Top_Shell_pcbmount_thumb.stl`](rotating_thumb/R-Top_Shell_pcbmount_thumb.stl) | 1 | <code>R-Top_Shell</code> の代わり |

- この一式は必ず組で使ってください。[親指固定版](FIXED_THUMB.ja.md)の手のひらの部品とは混ぜられません。
- 指先は4本とも、親指固定版と共通の [`Fingertip_S2015`](finger/Fingertip_S2015.stl)、[`Fingertip_Cover_S2015`](finger/Fingertip_Cover_S2015.stl) と、センサまたは[ダミーのパッド](finger/Dummy_S2015_TPU.stl)です（[指先の説明](FIXED_THUMB.ja.md#fingertip_s2015指先)）。
- 3本の指の Link、4本の Gimbal、3本の指の Finger_Frame、軸、ロッドは元の AmazingHand Enhanced と同じです。

### 印刷

- 指の根元側とそのカバーは、指先側を下に立てる向きが、支えの要る面がいちばん少なくなります。球の広がりの下に支えを付けてください。
- `Thumb_Bearing_Bracket` は手首側の端を下にし、層が両脚に沿う向きで印刷します。支えが要ります。
- カバーには壁の薄い所があります。支えはゆっくり外してください。

## 追加で必要なもの

| もの | 数 | 用途 |
|---|---|---|
| ベアリング MR84ZZ（4 × 8 × 3 mm） | 1 | 親指の回転軸 |
| M4 × 20 皿ネジ | 1 | 親指の回転軸 |
| 2.5 × 10 タッピングネジ | 4 | ブラケット |
| 2 × 8 タッピングネジ | 4 | 付け根カバー（3）、`Palm_Shell`（1） |
| 2 × 16 タッピングネジ | 1 | 付け根カバーどうし |
| 細い指のネジ | 4本分 | [親指固定版の「必要なもの」](FIXED_THUMB.ja.md#必要なもの指1本あたり)と同じ |

型式、購入先、価格は[部品表](../BOM.ja.md#3-親指回転版で追加する部品)にあります。

親指のロッドは1本だけで、球の中心間を 27.0 mm に合わせます。

## 組み立て

計算で確かめた順です。配線は計算に含めていません。

図のオレンジが、その手順で付ける部品です。青い矢印は動かす向きです。サーボ、ロッド、ネジ、基板は簡略な形で描いています。

<table>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_1.png" alt="1" width="346"></td>
<td valign="top">

**1.** 3本の指を、新しい根元側とカバーで組みます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_2.png" alt="2" width="450"></td>
<td valign="top">

**2.** サーボ枠に、内側から M4 皿ネジを通し、サーボ2個を付けます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_3.png" alt="3" width="324"></td>
<td valign="top">

**3.** 親指を開いた位置で、手首の部品の溝付きの穴に回転用サーボの軸を差し、手首側の穴からネジで留めます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_4.png" alt="4" width="411"></td>
<td valign="top">

**4.** 指を約 45° 曲げて、`Hand_Plate` に手のひら側から入れます。人差し指と中指は指先側へずらして入れ、下ろしながら手首側へ戻します。指を 60° 以上曲げると、付け根のネジに工具が届きます。

</td>
</tr>
<tr><td colspan="2">

**5.** ブラケットにベアリングを圧入します。指を伸ばし、ブラケットを `Hand_Plate` へ手のひら側から入れて、2.5 × 10 の4本で留めます。

<img src="images/assembly/rotating_5.png" alt="5" width="760">

</td></tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_6.png" alt="6" width="367"></td>
<td valign="top">

**6.** 親指のサーボの線を手首の部品の長穴に通し、親指を 30〜60° に回しておきます。`Hand_Plate` を少し指先側へずらして手の甲側から下ろし、手首側へ戻しながら、ベアリングを M4 ネジの先へ差します。手首の部品とは3本のネジで留めます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_7.png" alt="7" width="450"></td>
<td valign="top">

**7.** 親指、ロッド、付け根カバーを付けます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_8.png" alt="8" width="307"></td>
<td valign="top">

**8.** 親指を約 90° に向けて指を伸ばし、`Palm_Shell` を手のひら側からはめます。まっすぐ押すと指の付け根の球に軽くこすれるので、少し手首側へ寄せながらはめます。手のひら側から 2 × 8 の1本、手首側から4本で留めます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_9.png" alt="9" width="312"></td>
<td valign="top">

**9.** 手のひら基板を載せ（[ハードウェア編 6.](../electronics/README.ja.md#6-組み立て)）、`Top_Shell` を手の甲側からかぶせ、元のネジで留めます。

</td>
</tr>
<tr><td colspan="2">

**10.** 電源を入れる前に、手でゆっくり全範囲を動かし、当たりがないか確かめます。

</td></tr>
</table>

## 実物で確かめること

- 印刷の太りや支えの跡で、こすれないか。特に、指の付け根の球とまわりの縁、球と `Hand_Plate`、薬指とブラケット。削るときは球ではなく、まわりの部品の側を軽く削ってください
- `Hand_Plate` と手首の部品を留めるネジ3本、指の部品、カバーの強さ
- 指の付け根のネジの先が、何かに当たらないか（座面が元より 1.45 mm 深い）
- サーボとセンサのケーブルの通し方
- `Top_Shell` とサーボのすき間

[ソフト](../software/README.ja.md)の手のモデルとサンプルの親指の動きは、親指固定版に合わせたものです。親指回転版にはまだ対応していません。

## ライセンス

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。
Pollen Robotics の AmazingHand Enhanced と AmazingHand（CC BY 4.0）の部品を改変しています。主な変更は、付け根から回る親指とその支え・カバー、短い親指、球状の指の付け根、それに合わせた手のひらの部品です。

---

[← メカ](README.ja.md)
