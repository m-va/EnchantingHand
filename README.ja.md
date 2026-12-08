[English](README.md) | 日本語

# EnchantingHand

[AmazingHand](https://github.com/pollen-robotics/AmazingHand)（Pollen Robotics。[Enhanced](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced) とオリジナルの両方に対応）の手のひらに、
**Teensy 4.0 の制御基板** を入れ、指先に **Paxini PX6AX GEN4 触覚センサ**（DP-S2015-Elite）を付けるための改造キットです。

このプロジェクトは、**電気**（サーボを動かしセンサを読む手のひら基板）、**ソフト**（Teensy と PC のプログラム）、
**メカ**（基板とセンサを取り付ける 3D プリント部品）の3つに分けて開発を進めています。

<table>
<tr>
<th width="33%">1. <a href="electronics/README.ja.md">電気</a></th>
<th width="33%">2. <a href="software/README.ja.md">ソフト</a></th>
<th width="33%">3. <a href="mechanical/README.ja.md">メカ</a></th>
</tr>
<tr>
<td align="center"><a href="electronics/README.ja.md"><img src="electronics/images/palm_top.png" alt="手のひら基板" height="180"></a></td>
<td align="center"><a href="software/README.ja.md"><img src="software/images/paxini_viewer.png" alt="PC ビューア" height="180"></a></td>
<td align="center"><a href="mechanical/README.ja.md"><img src="mechanical/images/finger_overview.png" alt="触覚センサ付きの細い指" height="180"></a></td>
</tr>
<tr valign="top">
<td>Teensy 4.0、サーボ8個と触覚センサ4個までのコネクタ、USB-C PD の電源をまとめた手のひら基板。KiCad プロジェクト、ガーバーと JLCPCB 用データ、回路と Teensy のピン、注文、はんだ付け、取り付け（ハードウェア編）。</td>
<td>触覚センサ2個を読む Teensy のスケッチと、測定点マップや力を表示する PC ビューア。AmazingHand のサーボのサンプルを PC から、または Teensy 単独で動かす方法。おまけ：指のリンク機構ビューア（ソフトウェア編）。</td>
<td>基板を載せるために改造した手のひらの部品（Enhanced 用とオリジナル用）と、人差し指・親指用の、指先に触覚センサを付けた細い指。</td>
</tr>
</table>

作る順番は、基板を作る（1.）→ センサを確認する（2.）→ 部品を印刷して組み立てる（3.）です。

> **現在の状態（2026-11）**
> - **AmazingHand Enhanced（STS3032 サーボ）とオリジナルの AmazingHand（SCS0009 サーボ）** の両方に使えます。基板は同じで、手のひらの印刷部品が違います。
>   基板はどちらの手でも3か所（基板の図の下の左右と、上の長穴）で留めます（[メカ](mechanical/README.ja.md#オリジナルの-amazinghand-用palmoriginal)）。
> - 基板は**まだ実機で確認していません**（実機での確認は、旧バージョンの基板でのみ行いました）。オリジナルへの取り付けも CAD 上の確認だけです。
> - センサ付き指先と細い指の部品は、**まだ印刷も実機確認もしていません**（CAD 上の確認のみ）。
> - サーボを使うサンプル（[ソフト](software/README.ja.md) のサンプル2〜9）のうち、サンプル2（指1本）は SCS0009 で実機確認済みです。ほかはコンパイルまでの確認です。

## サーボを HLS3606M に置き換える（Enhanced）

Enhanced の STS3032 は、Feetech の **HLS3606M** に置き換えられます。

- **寸法は STS3032 と同じ**なので、指や手のひらの部品はそのまま使えます。
- **STS3032 よりトルクが大きい**サーボです。
- 位置の指令に加えて、**モーターの電流（＝トルク）を指令**できます。
- そのぶん**価格は高く**、1個 ¥5,830（STS3032 は ¥4,862）、8個で約 ¥7,700 上がります（[部品表](BOM.ja.md#サーボを-hls3606m-にする場合)）。

ソフトは両方のサーボに対応しています。Teensy 用のスケッチは、先頭の `// #define SERVO_HLS3606M` の `//` を消すだけで HLS3606M 用になります。速度の単位や電流の上限など、2つのサーボの違いはスケッチの中で吸収しています（[ソフト](software/README.ja.md#サーボの違いとこの基板のサーボ線)）。
電流の指令を使うと、指先の触覚センサで測った力を目標の値に保てます。そのためのサンプルが、[把持力の制御](software/README.ja.md#サンプル5触覚センサを使った把持力の制御grip_controlhls3606m)（サンプル5）と[人差し指と親指でつまむ](software/README.ja.md#サンプル6人差し指と親指でつまむpinch_controlhls3606m)（サンプル6）で、どちらも HLS3606M が必要です。

HLS3606M への対応はコンパイルまでの確認で、実際のサーボではまだ試していません。

## 必要なもの（概要）

部品の一覧・日本の購入先・価格は **[部品表（BOM）](BOM.ja.md)** にまとめています。価格の目安（右手1つ分、送料別）：

| | Enhanced（STS3032） | Enhanced（HLS3606M） | オリジナル（SCS0009） |
|---|---|---|---|
| サーボ1個 | ¥4,862 | ¥5,830 | ¥1,738 |
| 合計（日本） | 約 ¥76,000 | 約 ¥83,500 | 約 ¥51,000 |
| 合計（米国） | 約 $510 | 約 $575 | 約 $340 |

- AmazingHand 一式（公式の部品表と組立説明：[Enhanced](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced)、[オリジナル](https://github.com/pollen-robotics/AmazingHand)）。ただし手のひらの部品3つは [メカ](mechanical/README.ja.md) の STL（Enhanced 用またはオリジナル用）に置き換えます（Enhanced の Palm_Shell の交換は任意）。サーボドライバ基板と外付けの電源はいりません
- 手のひら基板（JLCPCB で部品実装まで注文できます）
- Teensy 4.0、2.54 mm ピンヘッダ
- Paxini PX6AX DP-S2015-Elite（GEN4、または GEN3）×2 と DF53 ケーブル
- USB-C PD 充電器かモバイルバッテリー（9 V 出力対応）

## Paxini のデータについて

センサの通信手順は Paxini のユーザーマニュアル（製品に付属）に従っています。
マニュアル、サンプルコード、3D モデル、測定点の座標表などの **Paxini の配布物は、このリポジトリには含めていません**。
ビューアで測定点を正しい位置に表示するには、製品付属の `PX6AX-GEN4-DP-S2015-Elite.xlsx` を使います（[ソフトウェア編](software/README.ja.md#測定点の座標表)）。

本プロジェクトは Pollen Robotics、Paxini、PJRC のいずれとも関係のない個人のプロジェクトです。

## ライセンス

| 対象 | ライセンス |
|---|---|
| ソフト（`software/`） | [MIT](LICENSE)。AmazingHand のサンプルを元にしたもの（`ah_finger_test/`、`ah_demo/`、`finger_monitor/`）は [Apache-2.0](software/LICENSE-Apache-2.0.txt) |
| 手のひら基板（`electronics/`） | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| 印刷部品（`mechanical/`） | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。AmazingHand の部品を改変したもの |

詳しくは [LICENSES.md](LICENSES.md) を見てください。

### 元にした作品

- **AmazingHand / AmazingHand Enhanced** — Pollen Robotics, https://github.com/pollen-robotics/AmazingHand
  機械設計は CC BY 4.0 です。`mechanical/` の STL は、その `R-Hand_Plate`、`R-Top_Shell`、`R-Wrist_Interface`（Enhanced 版とオリジナル版）、Enhanced の `R-Palm_Shell` と、指の部品 `Proximal`、`Distal` を改変したものです（変更内容は [mechanical/README.ja.md](mechanical/README.ja.md)）。
