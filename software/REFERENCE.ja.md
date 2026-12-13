[English](REFERENCE.md) | 日本語　[← ソフト](README.ja.md)

# ソフトの技術資料

自分でスケッチや PC のプログラムを書く人向けの参考情報です。使い方は [ソフトウェア編](README.ja.md) にあります。

- [通信フォーマット](#通信フォーマット)
- [センサとの通信](#センサとの通信)
- [サーボの違いと、この基板のサーボ線](#サーボの違いとこの基板のサーボ線)
- [指先の位置の計算](#指先の位置の計算)
- [おまけ：指のリンク機構ビューア](#おまけ指のリンク機構ビューア)

## 通信フォーマット

自分でプログラムを書く場合の参考です。`B` を送ったあと、Teensy は次のフレームを送ります。

```
0xA5 0x5A | type (1 byte) | len (2 bytes, little endian) | payload (len bytes) | CRC8
```

CRC8 は type から payload の最後までに対して、センサと同じ方式（初期値 0xFF、表引き）で計算します。

| type | 周期 | payload |
|---|---|---|
| 6 データ | 12 ms（`paxini_test`、`hand_firmware`） | `seq` u32、`t_us` u32、センサの数 u8（4）、続けてセンサ A、B、C、D の順に：世代 u8（4、3、0 = 使わない）、`flags` u8（bit0 合力 OK、bit1 測定点 OK）、Fx Fy Fz int16（0.05 N/LSB）、測定点の数 × (Fx int8, Fy int8, Fz uint8)（GEN4 は 85 点、GEN3 は 52 点、0 はなし）。GEN4 が 4 個で 1061 バイト |
| 1 データ | 12 ms（`finger_monitor`、`grip_control`、`pinch_control`） | 古い形式。センサ A、B（同じ世代）だけ：`seq` u32、`t_us` u32、続けてセンサごとに type 6 から世代のバイトを除いたもの。532 バイト（GEN4）/ 334 バイト（GEN3） |
| 2 状態 | 1 秒 | 入力電圧 mV u16、PD_PG u8、センサごとの ok, crc_err, no_response（u32）（A〜D。type 1 のスケッチは A、B。`ah_demo` はなし） |
| 3 文字 | 随時 | ASCII のメッセージ（再キャリブレーション完了など） |
| 4 サーボ | 12 ms、各データフレームの直前。`ah_demo` はデータフレームなし（`ah_demo` と `hand_firmware` は 8 個、`pinch_control` は 4 個、`finger_monitor` と `grip_control` は 2 個） | `seq` u32（続くデータフレームと同じ）、`t_us` u32、動作 u8（0 停止、1 閉じる、2 開く、3 脱力、4 デモ。把持のサンプルでは把持の状態）、サーボの数 u8、続けてサーボごとに 14 バイト：ID u8、flags u8（bit0 読み取り OK、bit1 トルクオン、bit2 目標あり）、目標位置・現在位置（サーボの種類によらず、2048 が中央、1 回転 4096）・速度（steps/s）・負荷（0.1 %）・電流（生の値）を int16、電圧 u8（0.1 V）、温度 u8（°C） |
| 5 把持 | 12 ms、サーボとデータのフレームの間（`grip_control`、`pinch_control`） | `seq` u32、`t_us` u32、状態 u8（0 待機、1 接近、2 把持、3 解放）、続けて int16：目標・力（0.01 N）、PI の出力・サーボ 1 と 2 の電流指令（mA）、曲げ・左右の角度（0.1°）、Kp（0.1 mA/N）、Ki（0.1 mA/N/s）。`pinch_control` は続けて人差し指と親指の \|F\|（0.01 N）、人差し指と親指の指先 x y z と PIP 軸の中心 x y z（0.1 mm、それぞれの指の座標系、サンプル6 参照。−32768 = なし） |

`hand_firmware`（サンプル7）は、type 5 の最後の int16 に把持のモード（0 指 1 本、1 つまむ）を加えます。
また、**PC から**次のフレームを受けます（形式は同じ。組み立ては `handlib/hand_protocol.py`）。

| type | payload |
|---|---|
| 0x10 サーボの目標 | mask u8（bit k = サーボ k+1）、続けてサーボ 1〜8 の目標 int16（MiddlePos からの 0.1°）、速度 u16（°/s、0 = 最高速） |
| 0x11 トルク | mask u8、オンのビット u8 |
| 0x12 把持 | モード u8（0 指 1 本、1 つまむ）、目標 int16（0.01 N）、Kp u16（0.1 mA/N）、Ki u16（0.1 mA/N/s）。0xFFFF = 変えない。把持中は目標・ゲインの変更になる |
| 0x13 解放 | なし |
| 0x14 ゼロ点合わせ | なし（待機中のみ） |

## センサとの通信

Paxini のユーザーマニュアルに書かれている手順で通信しています。GEN4 と GEN3 の違いは合力と測定点の数だけです。

| 項目 | 内容 |
|---|---|
| SPI | モード 3、MSB first、1 MHz（`Paxini.h` の `PX_SPI_HZ`） |
| 選択 | CS3/CS2/CS1 = 0/1/1（指先センサの工場出荷時アドレス）。全部 High で非選択 |
| 読み出し | `0xFB`、アドレス（2 バイト LE）、長さ（2 バイト LE）→ 25 µs 待ち → 状態 1 バイト + データ + CRC8 |
| 合力（GEN4） | アドレス 20050 から 6 バイト（Fx, Fy, Fz、int16、0.05 N/LSB） |
| 合力（GEN3） | アドレス 1008 から 3 バイト（Fx int8, Fy int8, Fz uint8、0.1 N/LSB）。スケッチで GEN4 と同じ単位・向き（押すと Fz がマイナス）に直して送ります |
| 測定点 | アドレス 1038 から 255 バイト（GEN4、85 点 × Fx, Fy, Fz）/ 156 バイト（GEN3、52 点） |
| ゼロ点合わせ | 書き込み `0x79`、アドレス 3 に 1 |

### GEN4 と GEN3 の混在、最大 4 個

GEN4 と GEN3 は、コネクタとピンの並び、SPI のモード、選択のアドレス、読み書きのコマンドが同じで、違うのは合力（アドレスと形式）と
測定点の数だけです。そのため同じ SPI のバスにつなげます。SCK、MOSI、MISO は全部のセンサで共通、CS の 3 本だけがセンサごとで、
MISO を動かすのは選ばれたセンサだけです。
[`Paxini.h`](sample1_paxini_test/Paxini.h)（`paxini_test` と `hand_firmware` が使う）はセンサごとに世代（`SENSOR_GEN`）を持ち、
type 6 のデータで送るので、PC 側はどの組み合わせでも表示できます。

| センサ | コネクタ | CS1、CS2、CS3（Teensy のピン） |
|---|---|---|
| A | J1 | 3、4、5 |
| B | J2 | 6、7、8 |
| C | J15（基板 v0.7） | 9、10、20 |
| D | J16（基板 v0.7） | 21、22、23 |

- GEN4 の 85 点を読むのに 1 MHz で約 2.2 ms（GEN3 は約 1.4 ms）、合力は約 0.2 ms かかります。
  `paxini_test` は 12 ms ごとに 4 個全部を読みます（GEN4 が 4 個で約 9 ms）。`hand_firmware` はサーボも読むので、合力は毎回
  全部のセンサを読み、測定点は 1 回に 2 個ずつ順番に読みます（`ARRAYS_PER_CYCLE`）。3〜4 個のときは測定点の表示が 24 ms ごとになります。
- 返事のないセンサは 0.5 秒に 1 回だけ読み直すので、何もつないでいないコネクタを 4 や 3 にしたままでも、ほとんど時間はかかりません
  （`no_response` の数は増えます）。
- サンプル5、8、9 のスケッチは、センサ A、B（同じ世代、`PAXINI_GEN`）だけを読みます。
- GEN3 の部分は GEN3 のマニュアルに従って書いたもので、実物では試していません。

## サーボの違いと、この基板のサーボ線

各サンプルにある [`BoardServo.h`](sample4_ah_demo/BoardServo.h) が、次の違いを吸収します。

| | SCS0009 | STS3032 | HLS3606M |
|---|---|---|---|
| ライブラリのクラス（FTServo） | `SCSCL` | `SMS_STS` | `HLSCL` |
| 位置 | 300° を 1024 段階、中央 511 | 360° を 4096 段階、中央 2048 | STS3032 と同じ |
| 速度の単位 | 1 step/s | 1 step/s | 50 steps/s（0.732 rpm） |
| 電流での制御 | なし | なし | 定電流モード（1 あたり 6.5 mA） |
| 電流の読み取り | 単位は未確認 | ×6.5 mA（仮定） | ×6.5 mA（Feetech のサンプルによる） |

HLS3606M には、位置の指令のたびに電流の上限 `HLS_CURRENT_LIMIT` = 200（1.3 A）も送ります。
HLS3606M は位置モード（モード 0、出荷時の設定）で使ってください。定電流モード（`EleMode()`）を試したあとは、`ServoMode(id)` で戻します。

**AmazingHand の Arduino サンプルをそのまま使えない理由。** この基板のサーボ線は、送信と受信を1本で切り替えて使います。

- Teensy の送信（ピン 1）は、ピン 2 が High の間だけサーボ線に出ます。`Serial1.transmitterEnable(2)` で自動的に切り替わります。
  これがないと、サーボは動きません。
- 受信（ピン 0）は常にサーボ線を聞いているので、Teensy が送ったデータが自分に戻ってきます。`BoardServo.h` がこれを捨てます。

**自分のスケッチでサーボを動かすとき**は、`BoardServo.h` を同じフォルダにコピーして使います。

```cpp
// #define SERVO_HLS3606M
// #define SERVO_SCS0009
#include "BoardServo.h"
BoardServo sc;

void setup() {
  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);   // この基板では必須
  sc.pSerial = &Serial1;
}
```

`MoveTo()`、`SyncMoveTo()` は、位置をサーボの steps（`servoPos()` で度から変換）、速度を steps/s（`servoSpeed()` で rad/s から変換）で指定します。
`Update(id)` でサーボの状態を読み、そのあと `ReadPos(-1)`、`ReadLoad(-1)` などで値を取り出します。FTServo のほかの関数もそのまま使えます。

## 指先の位置の計算

サンプル6 の `FingerKinematics.h`（C++）と `handlib/finger_kinematics.py`（Python）の計算方法です。

**指の座標系**（mm）：原点はジンバルの中心（MCP）、y はまっすぐな指の方向、z は手の甲の方向、x は1個目のサーボ（ID 1、3、5、7）の側です。
指先の点は Paxini GEN4 のパッドの中心（まっすぐな指で 0、85、−7）です。別の点にするときは `tip` / `tip0` を変えます。

**オリジナルの AmazingHand。** 指の部品（Proximal、Distal、Link、Gimbal、ロッド）はオリジナルと Enhanced で同じで、
違うのはサーボ側（サーボ、ホーン、指のフレーム）だけです。`Finger.original()`（Python）/ `fk.useOriginal()`（C++）で
オリジナルのサーボ側（ホーンの球の半径 5 mm、軸 y −32.4、ホーンの球がジンバルより 10.85 mm 下。Pollen の MuJoCo モデルと同じ）に切り替わります。

**モデル。** ホーンの球（半径 6 mm）が 33 mm のロッドで Link の球を引きます。Link と基節はジンバル上で回り、
[リンク機構ビューア](#おまけ指のリンク機構ビューア) の四節リンクで PIP が MCP に連動します。ジンバルは縦の軸まわりに回ります（左右）。サーボの角度の組ごとに、
2 本のロッドがちょうどその長さになる MCP と左右の角度を求めます。`MiddlePos` での 0 / 0 は、AmazingHand の調整と同じく
まっすぐな指です。サーボが指の反り返りの止まり（MCP −6°）より開こうとしている場合は、止まりに当たった姿勢を返します（`at_stop`）。

| サーボ 1、2 [度] | MCP | PIP | 左右 | 指先 x、y、z [mm] |
|---|---|---|---|---|
| 0、0 | 0 | 0 | 0 | 0、85、−7 |
| 30、−30 | 31 | 31 | 0 | 0、54、−60 |
| 80、−80 | 68 | 64 | 0 | 0、−8、−68 |
| 20、20 | 1 | 1 | −13 | 19、83、−9 |
| −30、30 | −6（止まり） | −6 | 0 | 0、85、5.5 |

**精度。** 同じ方法をオリジナルの手の寸法に当てはめると、Pollen が公開している AmazingHand（オリジナル）の MuJoCo モデルと
指先で 1.6 mm 以内で一致します。C++ 版は Python 版と 0.04 mm 以内で一致します。
Enhanced の手では、次の 3 点を図面から決めていて、**実機ではまだ確認していません**：
サーボの軸の位置 x ±6.05、y −32.0（STS3032 の図面）、ホーンの球がジンバルより 9.9 mm 下、1 個目のサーボが +x 側。

## おまけ：指のリンク機構ビューア

[`software/linkage_viewer/linkage_viewer.py`](linkage_viewer/linkage_viewer.py)

AmazingHand の指（1本）を横から見た2次元のモデルです。サーボのロッドが Link を回し、
4節リンク（O–O2–D–C）で付け根（MCP）と第2関節（PIP）が一緒に曲がる様子を確認できます。

![リンク機構ビューア](images/linkage_viewer.png)

- 左：指の横から見た図。点 O・O2 が根元の固定軸、C が PIP 軸、D が Link と先端側の節のピン、R がロッドの玉継手
- 右上：MCP 角度と PIP 角度の関係（点線は 1:1）
- 右下：MCP 角度とロッドの移動量の関係（マイナス = サーボ側に引く）
- 下のスライダ：ロッドの移動量

寸法は AmazingHand の CAD から読んだ値です。サーボホーンは描いておらず、ロッドは水平に描いています。先端側の節の長さ（約 40 mm）は図のための概算です。
動きの目安を見るためのもので、実物の可動範囲や当たりは考えていません。

```powershell
cd software/linkage_viewer
python -m venv .venv
.venv\Scripts\python -m pip install -r requirements.txt
.venv\Scripts\python linkage_viewer.py                          # ウィンドウで開く
.venv\Scripts\python linkage_viewer.py --rod -4                 # ロッド移動量 -4 mm から始める
.venv\Scripts\python linkage_viewer.py --phi 45 --png out.png   # MCP 45° の図を画像に保存
```

---

[← ソフト](README.ja.md)
