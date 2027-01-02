[English](ROTATING_THUMB.md) | 日本語　[← メカ](README.ja.md)

# 親指回転版（設計中）

<a href="https://m-va.github.io/EnchantingHand/?v=turn&lang=ja"><img src="images/hand_rotating_thumb.png" alt="親指回転版の完成イメージ" width="300"></a>

[3D で動かす](https://m-va.github.io/EnchantingHand/?v=turn&lang=ja)

AmazingHand Enhanced（右手）用に、親指が付け根から大きく回るようにした設計です。サーボは8個のままです。

> **形と動きは計算だけで確かめたもので、印刷も組み立てもしていません。** 部品の強さは、ベアリングを支える梁、`Hand_Plate` の脚、手首の部品だけを計算しました（脚と手首の部品は粗い見積もりです）。

## 動き

![手を開く、人差し指、中指、薬指へ](images/rotating_thumb_poses.png)

左から、手を開いたところ、親指を人差し指、中指、薬指へ近づけたところです。

- 親指のサーボ2個のうち1個が付け根の回転、もう1個が曲げを受け持ちます。横振りはありません。曲げるサーボが1個なので、曲げる力は[親指固定版](FIXED_THUMB.ja.md)（2個で曲げる）の約半分です。
- 付け根の回転は 0〜150° です。120° 以上では、親指の曲げを 50° までにしてください。
- 付け根カバーと手のひらのすき間は、回す途中で最大約 4〜5 mm まで開き、親指を開く向きに戻すと約 1 mm まで閉じます。**指やケーブルを挟まないよう注意してください。**
- 人差し指、中指、薬指の動きは、元の AmazingHand Enhanced とほぼ同じです。ただし、片方だけを深く曲げた隣どうしの指を横に寄せると、早く当たります（例：中指を 80° 曲げ、薬指を 15° 曲げたとき、薬指を中指側へ振れるのは約 32° まで）。この姿勢では、横振りの範囲を狭めてください。

## しくみ

![カバーを外したところと、手の甲側](images/rotating_thumb_inside_back.png)

左はカバーを外したところ、右は手の甲側です。

- 親指のサーボ2個を1つの枠（`Thumb_Servo_Frame`）にまとめ、枠ごと回します。
- 回転用サーボの出力軸を手首の部品に固定し、反対側の端をベアリングで支えます。ベアリングの梁は、`Hand_Plate` と一体の2本の脚に載ります。
- サーボとリンクは、親指と一緒に回るカバーで包みます。親指を開くと、カバーの正面が平らに近くなり、手のひらとつながります。この面で物を挟めるかは、まだ試していません。
- 3本の指の付け根にも、関節を中心にした球状のカバーを付けました。

## STL ファイル（`rotating_thumb/`）

| ファイル | 数 | 内容 |
|---|---|---|
| [`Finger_Proximal_ball_x3.stl`](rotating_thumb/Finger_Proximal_ball_x3.stl) | 3 | 人差し指、中指、薬指の根元側（3本共通）。付け根が球状 |
| [`Finger_Palm_Cover_ball_x3.stl`](rotating_thumb/Finger_Palm_Cover_ball_x3.stl) | 3 | 人差し指、中指、薬指の腹側のカバー（3本共通） |
| [`Thumb_Proximal_Short.stl`](rotating_thumb/Thumb_Proximal_Short.stl) | 1 | 親指の根元側。20 mm 短い |
| [`Thumb_Palm_Cover_Short.stl`](rotating_thumb/Thumb_Palm_Cover_Short.stl) | 1 | 親指の腹側のカバー |
| [`Thumb_Link_Short.stl`](rotating_thumb/Thumb_Link_Short.stl) | 1 | 親指の Link。20 mm 短い |
| [`Thumb_Servo_Frame.stl`](rotating_thumb/Thumb_Servo_Frame.stl) | 1 | 親指のサーボ2個を持ち、付け根で回る枠 |
| [`Thumb_Bearing_Bar.stl`](rotating_thumb/Thumb_Bearing_Bar.stl) | 1 | ベアリングを持つ梁。回転軸の指先側を支える |
| [`Thumb_Base_Cover_Palm.stl`](rotating_thumb/Thumb_Base_Cover_Palm.stl) | 1 | 親指の付け根カバー（手のひら側） |
| [`Thumb_Base_Cover_Back.stl`](rotating_thumb/Thumb_Base_Cover_Back.stl) | 1 | 親指の付け根カバー（手の甲側） |
| [`R-Hand_Plate_pcb_thumb.stl`](rotating_thumb/R-Hand_Plate_pcb_thumb.stl) | 1 | <code>R-Hand_Plate</code> の代わり。梁を載せる脚2本と一体 |
| [`R-Wrist_Interface_pcb_thumb.stl`](rotating_thumb/R-Wrist_Interface_pcb_thumb.stl) | 1 | <code>R-Wrist_Interface</code> の代わり。親指の軸の固定部と一体。回転用サーボは付属のホーンで留める |
| [`R-Palm_Shell_thumb.stl`](rotating_thumb/R-Palm_Shell_thumb.stl) | 1 | <code>R-Palm_Shell</code> の代わり |
| [`R-Top_Shell_pcbmount_thumb.stl`](rotating_thumb/R-Top_Shell_pcbmount_thumb.stl) | 1 | <code>R-Top_Shell</code> の代わり |

- この一式は必ず組で使ってください。2026年12月に形を大きく変え、2027年1月1日にも `R-Palm_Shell_thumb`、`R-Top_Shell_pcbmount_thumb`、`R-Wrist_Interface_pcb_thumb` を変えたので、それより前にダウンロードした部品とも混ぜられません。2027年1月2日に `R-Wrist_Interface_pcb_thumb` を、溝（セレーション）の印刷をやめてサーボ付属のホーンで留める形に変えました。ほかの部品は変わりません。[親指固定版](FIXED_THUMB.ja.md)の手のひらの部品とは混ぜられません。
- 指先は4本とも、親指固定版と共通の [`Fingertip_S2015`](finger/Fingertip_S2015.stl)、[`Fingertip_Cover_S2015`](finger/Fingertip_Cover_S2015.stl) と、センサまたは[ダミーのパッド](finger/Dummy_S2015_TPU.stl)です（[指のページ](FINGER.ja.md)）。
- 3本の指の Link、4本の Gimbal、3本の指の Finger_Frame、軸、ロッドは元の AmazingHand Enhanced と同じです。

### 印刷

- 指の部品は[指のページの「印刷」](FINGER.ja.md#印刷)を見てください。
- 付け根カバーなどには壁の薄い所があります。支えはゆっくり外してください。

## 追加で必要なもの

| もの | 数 | 用途 |
|---|---|---|
| ベアリング MR84ZZ（4 × 8 × 3 mm） | 1 | 親指の回転軸 |
| M4 × 20 皿ネジ | 1 | 親指の回転軸 |
| 2.5 × 12 タッピングネジ | 1 | ベアリングの梁（輪に近い側） |
| 2.5 × 10 タッピングネジ | 1 | ベアリングの梁（反対側） |
| 2 × 8 タッピングネジ | 4 | 付け根カバー（3）、`Palm_Shell`（1） |
| 2 × 16 タッピングネジ | 1 | 付け根カバーどうし |
| M2 × 5 小ネジ（頭の直径 4 mm 以下） | 4 | 回転用サーボのホーン |
| サーボ付属の丸い金属ホーン | 1 | 回転用サーボ。円板の直径 18 mm、厚さ 2 mm、全体の高さ 4.5 mm、M2 のネジ穴 8 つ（直径 12 mm の円の上）。印刷の前に、手元のホーンの寸法を確かめてください |
| 細い指のネジ | 4本分 | [指のページの「必要なもの」](FINGER.ja.md#必要なもの指1本あたり) |

型式、購入先、価格は[部品表](../BOM.ja.md#3-親指回転版で追加する部品)にあります。

親指のロッドは1本だけで、球の中心間を 27.0 mm に合わせます。

## 組み立て

計算で確かめた順です。配線は計算に含めていません。

図のオレンジが、その手順で付ける部品です。青い矢印は動かす向きです。サーボ、ロッド、ネジ、基板は簡略な形で描いています。

<table>
<tr>
<td width="470" align="center"><img src="images/assembly/finger_done.png" alt="1" width="100"></td>
<td valign="top">

**1.** 人差し指、中指、薬指の3本を作ります。作り方は[指のページ](FINGER.ja.md#組み立て)にあります。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_2.png" alt="2" width="450"></td>
<td valign="top">

**2.** サーボ枠に、内側から M4 皿ネジを通し、サーボ2個を付けます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_3a.png" alt="3a" width="400"><br><img src="images/assembly/rotating_3.png" alt="3" width="330"></td>
<td valign="top">

**3.** サーボ付属の丸いホーンを、中央の出っ張りを上にして手首の部品のくぼみに入れます。手首側の筒の中から、M2 × 5 のネジ4本をホーンのネジ穴に締めます（ホーンの残りの4つの穴は使いません）。

次に、親指を開いた位置で回転用サーボの軸をホーンに差し、手首側の中央の穴からサーボのネジで留めます。軸の歯は 14.4° おきなので、細かい角度はソフトで合わせます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_4.png" alt="4" width="420"></td>
<td valign="top">

**4.** 指を約 45° 曲げて、`Hand_Plate` に手のひら側から入れます。人差し指と中指は指先側へずらして入れ、下ろしながら手首側へ戻します。指を 60° 以上曲げると、付け根のネジに工具が届きます。

</td>
</tr>
<tr><td colspan="2">

**5.** 梁の輪にベアリングを圧入します。指を伸ばし、梁を手のひら側から `Hand_Plate` の脚2本に載せて、ネジ2本で留めます。輪に近い側が 2.5 × 12、反対側が 2.5 × 10 です。ネジは、頭が直径 5 mm の穴に入るものを使います。

<img src="images/assembly/rotating_5.png" alt="5" width="760">

</td></tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_6.png" alt="6" width="300"></td>
<td valign="top">

**6.** 親指のサーボの線を手首の部品の長穴に通し、親指を 30〜60° に回しておきます。`Hand_Plate` を少し指先側へずらして手の甲側から下ろし、手首側へ戻しながら、ベアリングを M4 ネジの先へ差します。手首の部品とは3本のネジで留めます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_7.png" alt="7" width="300"></td>
<td valign="top">

**7.** [指のページ](FINGER.ja.md#組み立て)の手順で親指を組み、ロッドと一緒に付けます。付け根カバーは `Thumb_Base_Cover_Back` だけを付け、親指を 135〜150° に回して 2 × 8 の1本で留めます。`Thumb_Base_Cover_Palm` はまだ付けません（先に付けると `Palm_Shell` が入りません）。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_8.png" alt="8" width="340"></td>
<td valign="top">

**8.** 親指を約 90° に向けて指を伸ばし、`Palm_Shell` を手のひら側からはめます。横に 1 mm ずれるとこすれるか当たるので、まっすぐはめます。手のひら側から 2 × 8 の1本、手首側から4本で留めます。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_9.png" alt="9" width="300"></td>
<td valign="top">

**9.** 親指を 0〜60° に回し、`Thumb_Base_Cover_Palm` を外からはめて、2 × 8 の2本と 2 × 16 の1本で留めます。深い穴の底に入るネジがあるので、細いドライバーを使います。

</td>
</tr>
<tr>
<td width="470" align="center"><img src="images/assembly/rotating_10.png" alt="10" width="361"></td>
<td valign="top">

**10.** 手のひら基板を載せ（[ハードウェア編 6.](../electronics/README.ja.md#6-組み立て)）、`Top_Shell` を手の甲側からかぶせ、元のネジで留めます。

</td>
</tr>
<tr><td colspan="2">

**11.** 電源を入れる前に、手でゆっくり全範囲を動かし、当たりがないか確かめます。

</td></tr>
</table>

## 実物で確かめること

- 印刷の太りや支えの跡で、こすれないか。特に、曲げた指と `Palm_Shell` の指側の縁（すき間は狭い所で約 0.6 mm）、指の付け根の球とまわりの縁、球と `Hand_Plate`、親指の付け根カバーとまわりの部品。削るときは球ではなく、まわりの部品の側を軽く削ってください
- `Hand_Plate` の脚、`Hand_Plate` と手首の部品を留めるネジ3本、指の部品、カバーの強さ
- 回転用サーボのホーンを留める M2 ネジ4本（片側に寄っている）で足りるか、ゆるまないか
- 指の付け根のネジの先が、何かに当たらないか（座面が元より 1.45 mm 深い）
- 親指の付け根カバーの平らな面で物を挟めるか、力が足りるか
- サーボとセンサのケーブルの通し方
- `Top_Shell` とサーボのすき間

[ソフト](../software/README.ja.md)のサンプルは、設定を1行変えると親指回転版で使えます（[使い方](../software/README.ja.md#親指回転版で使う)）。

## ライセンス

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。
Pollen Robotics の AmazingHand Enhanced と AmazingHand（CC BY 4.0）の部品を改変しています。主な変更は、付け根から回る親指とその支え・カバー、短い親指、球状の指の付け根、それに合わせた手のひらの部品です。

---

[← メカ](README.ja.md)
