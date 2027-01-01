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
<td align="center"><a href="software/README.ja.md"><img src="software/images/tactile_map.png" alt="PC ビューアの触覚センサの表示（模擬データ）" height="180"></a></td>
<td align="center"><a href="mechanical/README.ja.md"><img src="mechanical/images/hand_rotating_thumb.png" alt="親指回転版の完成イメージ" height="180"></a></td>
</tr>
<tr valign="top">
<td>Teensy 4.0、サーボ8個と触覚センサ4個までのコネクタ、USB-C PD の電源をまとめた手のひら基板。KiCad プロジェクト、ガーバーと JLCPCB 用データ、回路と Teensy のピン、注文、はんだ付け、取り付け（ハードウェア編）。</td>
<td>触覚センサ2個を読む Teensy のスケッチと、測定点マップや力を表示する PC ビューア。AmazingHand のサーボのサンプルを PC から、または Teensy 単独で動かす方法。おまけ：指のリンク機構ビューア（ソフトウェア編）。</td>
<td>基板を載せるために改造した手のひらの部品（Enhanced 用とオリジナル用）と、指先に触覚センサを付けられる細い指。親指が付け根から回る版も設計中。</td>
</tr>
</table>

作る順番は、基板を作る（1.）→ センサを確認する（2.）→ 部品を印刷して組み立てる（3.）です。

> **現在の状態（2026-12）**
> - **AmazingHand Enhanced（STS3032 サーボ）とオリジナルの AmazingHand（SCS0009 サーボ）** の両方に使えます。基板は同じで、手のひらの印刷部品が違います。
>   基板はどちらの手でも3か所（基板の図の下の左右と、上の長穴）で留めます（[メカ](mechanical/FIXED_THUMB.ja.md#オリジナルの-amazinghand-用palmoriginal)）。
> - 基板（v0.7）は、触覚センサを1個つないで読めることまで実機で確認しました。**センサ2個の同時接続は、まだ正しく読めておらず調査中です。** サーボは旧版の基板 v0.5 でのみ確認しています。
> - サーボを使うサンプル（[ソフト](software/README.ja.md) のサンプル3〜10）のうち、サンプル3（指1本）とサンプル4（`ah_demo` で手全体、ビューアの 3D 表示）は SCS0009 で実機確認済みです。ほかはコンパイルや模擬データでの確認までです。

## 必要なもの（概要）

手（AmazingHand）とサーボは、次の3通りから選べます。手のひら基板とソフトは共通です。

| | オリジナルの AmazingHand ベース | AmazingHand Enhanced ベース | Enhanced ベース（サーボを HLS3606M に置き換え） |
|---|---|---|---|
| サーボ | SCS0009 | STS3032 | HLS3606M |
| サーボ1個 | ¥1,738 | ¥4,862 | ¥5,830 |
| 合計（センサなし） | 約 ¥34,000 | 約 ¥62,000 | 約 ¥69,000 |
| 合計（センサ2個） | 約 ¥50,000 | 約 ¥78,000 | 約 ¥85,000 |
| 合計（センサ4個） | 約 ¥66,000 | 約 ¥94,000 | 約 ¥101,000 |

- 合計は右手1つ分の目安（送料別）です。Enhanced ベースは[親指回転版](mechanical/ROTATING_THUMB.ja.md)（設計中）、オリジナルベースは[親指固定版](mechanical/FIXED_THUMB.ja.md)の価格です（親指回転版は Enhanced 用）。部品の一覧・購入先・価格は **[部品表（BOM）](BOM.ja.md)** にまとめています。
- **HLS3606M** は STS3032 と寸法が同じで、Enhanced の部品のまま置き換えられます。トルクが大きく、モーターの電流（＝トルク）も指令できます。
  Teensy 用のスケッチは、先頭の `// #define SERVO_HLS3606M` の `//` を消すだけで HLS3606M 用になります（[ソフト](software/README.ja.md#サーボの種類の選び方)）。
  触覚センサで把持力を保つサンプル（[サンプル8](software/README.ja.md#サンプル8把持力を保つhls3606m)・[9](software/README.ja.md#サンプル9人差し指と親指でつまむhls3606m)）は HLS3606M が必要です。HLS3606M への対応はコンパイルまでの確認です。

ほかに必要なもの：

- AmazingHand 一式（公式の部品表と組立説明：[Enhanced](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced)、[オリジナル](https://github.com/pollen-robotics/AmazingHand)）。ただし手のひらの部品（Enhanced は4つ、オリジナルは3つ）は [メカ](mechanical/FIXED_THUMB.ja.md) の STL（Enhanced 用またはオリジナル用）に置き換えます。Enhanced は4本とも指の根元側も替えます。サーボドライバ基板と外付けの電源はいりません
- 手のひら基板（JLCPCB で部品実装まで注文できます）
- Teensy 4.0、2.54 mm ピンヘッダ
- Paxini PX6AX DP-S2015-Elite（GEN4、または GEN3）と DF53 ケーブル（使う数だけ。4個まで）
- USB-C PD 充電器かモバイルバッテリー（9 V 出力対応）

## Paxini のデータについて

センサの通信手順は Paxini のユーザーマニュアル（製品に付属）に従っています。
マニュアル、サンプルコード、3D モデル、測定点の座標表などの **Paxini の配布物は、このリポジトリには含めていません**。
ビューアで測定点を正しい位置に表示するには、製品付属の `PX6AX-GEN4-DP-S2015-Elite.xlsx` を使います（[ソフトウェア編](software/README.ja.md#2-測定点の位置の表を置く)）。

本プロジェクトは Pollen Robotics、Paxini、PJRC のいずれとも関係のない個人のプロジェクトです。

## ライセンス

| 対象 | ライセンス |
|---|---|
| ソフト（`software/`） | [MIT](LICENSE)。AmazingHand のサンプルを元にしたもの（`sample3_ah_finger_test/`、`sample4_ah_demo/`、`sample5_finger_monitor/`）は [Apache-2.0](software/LICENSE-Apache-2.0.txt) |
| 手のひら基板（`electronics/`） | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| 印刷部品（`mechanical/`） | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。AmazingHand の部品を改変したもの |

詳しくは [LICENSES.md](LICENSES.md) を見てください。

### 元にした作品

- **AmazingHand / AmazingHand Enhanced** — Pollen Robotics, https://github.com/pollen-robotics/AmazingHand
  機械設計は CC BY 4.0 です。`mechanical/` の STL は、その `R-Hand_Plate`、`R-Top_Shell`、`R-Wrist_Interface`（Enhanced 版とオリジナル版）、Enhanced の `R-Palm_Shell` と、指の部品 `Proximal`、`Distal` を改変したものです（変更内容は[親指固定版](mechanical/FIXED_THUMB.ja.md)と[親指回転版](mechanical/ROTATING_THUMB.ja.md)のページ）。
