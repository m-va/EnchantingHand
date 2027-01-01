[English](README.md) | 日本語　[← トップページ](../README.ja.md)

# ソフト（ソフトウェア編）

手のひら基板の Teensy 4.0 と PC で動かすサンプルです。上から順に試せます。

| | フォルダ | 内容 | サーボ | ビューア |
|---|---|---|---|---|
| [サンプル1](#サンプル1触覚センサを読む文字) | [`sample1_paxini_test/`](sample1_paxini_test/) | 触覚センサの値を文字で見る | なし | — |
| [サンプル2](#サンプル2触覚センサを読むビューア) | `sample1_paxini_test/` ＋ [`hand_viewer/`](hand_viewer/) | 触覚センサの値を PC の画面で見る | なし | ○ |
| [サーボの準備](#サーボの準備id-を設定する) | [`servo_id/`](servo_id/) | サーボの ID を設定する | 全種類 | — |
| [サンプル3](#サンプル3指1本のサーボを動かす) | [`sample3_ah_finger_test/`](sample3_ah_finger_test/) | 指1本を動かす | 全種類 | — |
| [サンプル4](#サンプル4手全体を動かす3d-表示) | [`sample4_ah_demo/`](sample4_ah_demo/)、[`sample4_servo_bridge/`](sample4_servo_bridge/) | 手全体を動かし、3D の手を表示する | 全種類 | ○ |
| [サンプル5](#サンプル5センササーボ) | [`sample5_finger_monitor/`](sample5_finger_monitor/) | 指1本を動かしながら、センサとサーボの値を見る | 全種類 | ○ |
| [サンプル6](#サンプル6指先の位置を計算する) | [`sample6_fingertip_monitor/`](sample6_fingertip_monitor/) | サーボの角度から指先の位置を計算する | 全種類 | — |
| [サンプル7](#サンプル7pc-のプログラムから手を動かす) | [`sample7_hand_firmware/`](sample7_hand_firmware/)、[`sample7_hand_simple/`](sample7_hand_simple/) | 自分の Python プログラムから手を動かす | 全種類（把持は HLS3606M） | ○ |
| [サンプル8](#サンプル8把持力を保つhls3606m) | [`sample8_grip_control/`](sample8_grip_control/) | 指1本で物を押さえ、力を一定に保つ | HLS3606M のみ | ○ |
| [サンプル9](#サンプル9人差し指と親指でつまむhls3606m) | [`sample9_pinch_control/`](sample9_pinch_control/) | 2本の指でつまみ、力を一定に保つ | HLS3606M のみ | ○ |
| [サンプル10](#サンプル10ros-2-から手を動かす) | [`sample10_ros2/`](sample10_ros2/) | ROS 2 から手を動かす | 全種類（把持は HLS3606M） | ○ |

親指が付け根から回る[親指回転版](../mechanical/ROTATING_THUMB.ja.md)の手では、先に[親指回転版で使う](#親指回転版で使う)を読んでください。

「全種類」は SCS0009、STS3032、HLS3606M です。[ビューア](#ビューアの詳細)（`hand_viewer/`）は、全部のサンプルで共通に使います。

**実機で確認したもの：** サンプル1・2（基板 v0.7、GEN4 のセンサ1個）と、サンプル3・4（基板 v0.5、サーボは SCS0009。サンプル4 は `ah_demo` とビューアの 3D 表示）です。
ほかのサンプルと、STS3032・HLS3606M、親指回転版は、コンパイルや計算、模擬データでの確認までです。

## 開発環境の準備

1. [Arduino IDE 2](https://www.arduino.cc/en/software) を入れます。
2. File → Preferences → Additional boards manager URLs に次を追加します。
   ```
   https://www.pjrc.com/teensy/package_teensy_index.json
   ```
3. Boards Manager で **Teensy (for Arduino IDE 2.0.4 or later)** をインストールします（1.62.0 で確認）。
4. サーボを使うときは、Library Manager で **FTServo**（FEETECH 作、2.0.0 で確認）をインストールします。
   古い **SCServo** が入っている場合は削除してください（どちらも `SCServo.h` を持つため、ぶつかります）。
5. ビューアなど PC のプログラムを使うときは、[Python](https://www.python.org/downloads/) 3.10 以降を入れます。
6. このリポジトリをダウンロードします（GitHub の Code → Download ZIP、または `git clone`）。

### スケッチの書き込み方

どのサンプルでも同じです。

1. **USB-C（PD 9 V）をつないだまま**、Teensy の micro-USB を PC につなぎます。
   VIN–VUSB をカットしているので、micro-USB だけでは動きません（[ハードウェア編](../electronics/README.ja.md#4-はんだ付け)）。
2. サンプルのフォルダの `.ino` を Arduino IDE で開き、先頭の設定を合わせます。
3. Tools → Board → **Teensy 4.0**、Tools → USB Type → **Serial**、Tools → Port → Teensy のポートを選びます。
4. Upload を押します。初回は Teensy Loader が開くので、必要なら Teensy の PROG ボタンを押します。

書き込んだスケッチは Teensy に残り、次に電源を入れたときも自動で動きます。
**ビューアや Python のプログラムは、書き込む前に閉じるか切断してください**（ポートは1つのプログラムしか使えません）。

### サーボの種類の選び方

サーボを使うサンプルは、スケッチの先頭でサーボの種類を選びます（サンプル8・9 は HLS3606M 専用なので不要です）。

```cpp
// #define SERVO_HLS3606M
// #define SERVO_SCS0009
```

| サーボ | することは |
|---|---|
| SCS0009（オリジナルの AmazingHand） | `// #define SERVO_SCS0009` の先頭の `//` を消す |
| STS3032（AmazingHand Enhanced） | そのまま |
| HLS3606M | `// #define SERVO_HLS3606M` の先頭の `//` を消す |

### 親指回転版で使う

サンプルは、そのままでは親指固定版の動きをします。[親指回転版](../mechanical/ROTATING_THUMB.ja.md)（STS3032 か HLS3606M の右手）では、サンプル3〜7・9 のスケッチの先頭で、次の行の `//` を消してから書き込みます。サーボの種類も、いつも通りに選びます。

```cpp
// #define ROTATING_THUMB
```

| サーボ | 役割 | 範囲 |
|---|---|---|
| ID 7（ロッドのある側） | 親指を曲げる | 0〜50° |
| ID 8（軸が手首の部品に固定された側） | 親指を付け根から回す | 0°（開く）〜150° |

最初に動かすとき：

1. 親指のサーボの ID を、上の表に合わせます。
2. サンプル3 に `#define ROTATING_THUMB` を設定して書き込みます。親指だけが、ゆっくり 60° 回って 30° 曲がり、元に戻ります。手のひらの側に回り、内側に曲がれば正しい向きです。
3. 逆に動くときは、すぐに USB-C を抜きます。`RotatingThumb.h` の `THUMB_ROTATION_SIGN`（回転）か `THUMB_BEND_SIGN`（曲げ）を `+1` にします。このファイルは各サンプルのフォルダにあるので、使うサンプルの全部で変えます。PC のプログラムも使うときは、`handlib/rotating_thumb.py` の `ROTATION_SIGN`、`BEND_SIGN` も同じ値にします。
4. 親指を開いてまっすぐにした姿勢（回転 0°、曲げ 0°）がずれていれば、`MiddlePos`（サンプル3 では `MiddlePos_1` が ID 7、`MiddlePos_2` が ID 8）で合わせます。

PC のプログラムでは、次のように指定します。

| プログラム | 指定 |
|---|---|
| ビューア（3D の手、模擬データ） | `--rotating-thumb` |
| サンプル7 の `hand_simple.py` | `--rotating-thumb` |
| サンプル10 の `hand.yaml` | `rotating_thumb: true` |

サンプル4 の B（AmazingHand の Python サンプル）は親指固定版の動きなので、親指回転版では使わないでください。サンプル8 は、親指以外の指で使います。

> 向き、範囲、ほかの指に当たらないことは、CAD からの計算で決めました。実物ではまだ確認していません。

## サンプル1：触覚センサを読む（文字）

`paxini_test`：触覚センサの値をシリアルモニタに表示します。

**使うもの：** 基板、Teensy、触覚センサ（1〜4個）

### 手順

1. 電源を切った状態で、センサを1個だけ J1（センサ A）に挿します。
   センサは電源を入れた瞬間に通信方式を決めるので、**抜き挿しは必ず電源を切ってから**行います。
2. [`sample1_paxini_test/sample1_paxini_test.ino`](sample1_paxini_test/sample1_paxini_test.ino) を開き、`SENSOR_GEN` にコネクタごとのセンサの種類を書きます。
   `4` = GEN4、`3` = GEN3、`0` = 何もつながない。GEN4 と GEN3 は混ぜて使えます。
   ```cpp
   //                                 A (J1)  B (J2)  C (J15)  D (J16)
   const uint8_t SENSOR_GEN[PX_MAX] = {4,      4,      4,       4};
   ```
   C（J15）と D（J16）があるのは基板 v0.7 からです。
3. 書き込んで（[書き込み方](#スケッチの書き込み方)）、Serial Monitor を 115200 baud で開きます。
4. センサの合力（N）が流れます。センサを押すと、Fz がマイナスの方向に変わります。
   ```
   A_Fx:0.00 A_Fy:0.05 A_Fz:-1.20 B_Fx:nan B_Fy:nan B_Fz:nan
   ```
   Serial Plotter を開くと、同じ値がグラフになります。
5. うまく読めたら、電源を切って残りのセンサも挿します。

### コマンド（入力して Enter）

| 入力 | 動作 |
|---|---|
| `1` … `4` | センサ A … D の全測定点（GEN4 は 85 点、GEN3 は 52 点）を1回表示 |
| `c` | 全部のセンサのゼロ点合わせ。約1秒、センサに触れないでください |
| `p` | 表示の一時停止 / 再開 |
| `s` | 電源の状態と、センサごとの通信の成功・エラーの回数 |

### うまく読めないとき

`nan` が出るセンサは読めていません。`s` を送り、増えている数で見分けます。

| 増えている数 | 意味 | 確認すること |
|---|---|---|
| `no_response` | センサから返事がない | ケーブルの向き、挿し込み、+5 V。電源を入れ直す |
| `crc_err` | 返事はあるがデータが壊れている | `SENSOR_GEN` の 4 と 3 が合っているか。合っていれば `Paxini.h` 先頭の `PX_SPI_HZ` を `500000` などに下げる |

`PD_PG = HIGH` のときは、USB-C から 9 V が来ていません。9 V の PD に対応した充電器かモバイルバッテリーを使ってください。

## サンプル2：触覚センサを読む（ビューア）

サンプル1 と同じスケッチのまま、PC のビューア `hand_viewer` で、測定点ごとの力と合力を画面に表示します。

![触覚センサの表示（模擬データ）](images/sample2_viewer.png)

### 1. ビューアを準備する（最初の1回だけ）

PowerShell を開き、ダウンロードしたリポジトリのフォルダで次を実行します。

```powershell
cd software\hand_viewer
```
```powershell
python -m venv .venv
```
```powershell
.venv\Scripts\python -m pip install -r requirements.txt
```

### 2. 測定点の位置の表を置く

Paxini の製品付属データの「Coordinates of Taxels」フォルダにある `PX6AX-GEN4-DP-S2015-Elite.xlsx` を、
`hand_viewer` フォルダ（`hand_viewer.py` と同じ場所）にコピーします。Paxini の配布物なので、リポジトリには入れていません。
表がなくても動きますが、測定点が実物と違う格子状に並びます。

### 3. 画面を試す（基板なし）

基板がなくても、模擬データで画面を確かめられます。

```powershell
.venv\Scripts\python hand_viewer.py --demo sensor
```

### 4. センサの値を見る

1. [サンプル1](#サンプル1触覚センサを読む文字) のスケッチを Teensy に書き込みます（書き込み済みならそのまま）。
2. Arduino IDE の **Serial Monitor と Serial Plotter を閉じます**。開いたままだと、ビューアがポートを使えません。
3. USB-C（PD 9 V）と Teensy の micro-USB がつながっていることを確かめて、ビューアを起動します。
   ```powershell
   .venv\Scripts\python hand_viewer.py
   ```
   Teensy を自動で探してつなぎます。
4. つながらないときは、左上の **Port** で `[Teensy]` と付いたポートを選び、**Connect** を押します。
5. 何も触れていない状態で **Recalibrate (zero)** を押し、ゼロ点を合わせます。
6. センサを押すと、押した場所の点が大きく明るくなります。

### 画面の見方

| 場所 | 内容 |
|---|---|
| 上の図 | 指先を真上から見た測定点。色と大きさが押す力（Fz）、線が横向きの力（Fx、Fy） |
| 下のグラフ | 合力 Fx、Fy、Fz [N] の直近 10 秒 |
| 一番下の行 | 受信の速さ（正常なら約 83 frames/s）、入力電圧、PD の状態、センサごとの通信エラーの回数 |

使うボタンは **Recalibrate (zero)**（ゼロ点合わせ）、**Freeze view**（表示の一時停止）、**Record CSV**（記録の開始・停止。`hand_viewer/logs/` に保存）です。
終わるときは、ウィンドウを閉じます。ほかの機能は [ビューアの詳細](#ビューアの詳細) を見てください。

## サーボの準備：ID を設定する

`servo_id`：サーボの ID を調べ、書き換えます。

新品のサーボは、どれも ID が 1 です。**組み立てる前に**、1個ずつ次の ID にします。

| 指 | 人差し指 | 中指 | 薬指 | 親指 |
|---|---|---|---|---|
| ID | 1、2 | 3、4 | 5、6 | 7、8 |

1. [`servo_id/servo_id.ino`](servo_id/servo_id.ino) を開き、[サーボの種類](#サーボの種類の選び方) を選んで書き込みます。
2. サーボを **1個だけ**、基板裏のサーボ用コネクタ J3〜J10 のどれかに挿します（どれに挿しても同じです）。
3. シリアルモニタを開いて Enter を押すと、見つかった ID が出ます。
4. 新しい ID（例：`2`）を入力して Enter を押します。
5. 次のサーボに挿し替えて、3〜4 を繰り返します。

サーボが見つからないときは、シリアルモニタに出る電源とサーボ線の確認結果とヒントを見てください。

> ID の読み取りは SCS0009 で実機確認済みです。ID の書き換えは未確認です。

## サンプル3：指1本のサーボを動かす

`ah_finger_test`：指1本が動くことを確かめます。閉じる（3秒）→ 開く（1秒）→ 脱力（3秒）を繰り返します。

**使うもの：** 基板、Teensy、組み立てた指1本（[ID 設定済み](#サーボの準備id-を設定する)）

1. 2個のサーボを、J3〜J10 のどれかに挿します（どれに挿しても同じです）。
2. [`sample3_ah_finger_test/sample3_ah_finger_test.ino`](sample3_ah_finger_test/sample3_ah_finger_test.ino) を開き、先頭を設定します。
   - [サーボの種類](#サーボの種類の選び方)
   - `ID_1`、`ID_2`：動かす指の ID（人差し指なら 1 と 2）。[親指回転版](#親指回転版で使う)の設定にすると、親指（7 と 8）になります
   - `MiddlePos_1`、`MiddlePos_2`：中央からのずれ [度]。最初は 0
3. 指の周りに物がないことを確かめて、書き込みます。**約1秒後に動き始めます。** 次からは、電源を入れるだけで動きます。
4. シリアルモニタに、2個のサーボの角度が出ます。`no reply` と出るときは、ID と挿し込みを確かめてください。

**止め方：** USB-C のケーブルを抜きます（サーボの電源が切れます）。micro-USB を抜くだけでは止まりません。
次に電源を入れても動かないようにするには、サンプル1 など別のスケッチを書き込みます。

> SCS0009 で実機確認済みです。

## サンプル4：手全体を動かす＋3D 表示

手全体（サーボ8個）を動かします。方法は2つあります。

| 方法 | スケッチ | ビューア |
|---|---|---|
| A. Teensy だけで動かす（まずはこれ） | `ah_demo` | 3D の手とサーボのグラフを表示できる |
| B. AmazingHand の Python サンプルを PC から動かす | `servo_bridge` | 使えない（ポートを Python が使うため） |

**使うもの：** 基板、Teensy、組み立てた手（ID 1〜8 を設定済み）

### A. Teensy だけで動かす（ah_demo）

開閉、広げる、指差し、ピース、チョキ、つまむなどを順に繰り返します。

1. [`sample4_ah_demo/sample4_ah_demo.ino`](sample4_ah_demo/sample4_ah_demo.ino) を開き、先頭を設定します。
   - [サーボの種類](#サーボの種類の選び方)。SCS0009 を選ぶと、ポーズと速度もオリジナルの AmazingHand のものに変わります
   - `Side`：1 = 右手、2 = 左手
   - `MiddlePos[8]`：サーボ 1〜8 の中央からのずれ [度]
   - [親指回転版](#親指回転版で使う)では `#define ROTATING_THUMB`。最後に、親指の先を人差し指、中指、薬指に順に合わせる動きが加わります
2. 手の周りに物がないことを確かめて、書き込みます。**約1秒後に動き始めます。** 次からは、電源を入れるだけで動きます。

**止め方：** ビューアの **Finger start/stop** を押すか、シリアルモニタで `m` を送ると、脱力して止まります。もう一度で続きから動きます。
すぐに電源ごと止めるときは、USB-C のケーブルを抜きます。

#### ビューアで 3D の手を表示する

ビューアの準備がまだなら、[サンプル2](#1-ビューアを準備する最初の1回だけ) の手順 1 を済ませます。`ah_demo` を動かしたまま、シリアルモニタを閉じます。
PowerShell でリポジトリのフォルダから `hand_viewer` フォルダに移り、ビューアを起動します（別のフォルダにいると `.venv` が見つからないエラーになります）。

```powershell
cd software\hand_viewer
```
```powershell
.venv\Scripts\python hand_viewer.py --hand3d
```

SCS0009（オリジナルの AmazingHand）では `--original` を付けます。

```powershell
.venv\Scripts\python hand_viewer.py --hand3d --original
```

サーボ8個のグラフと、3D の手のウィンドウが開きます。**実物と同じ指が、同じように曲がるか**を見てください。違う指が動くときは、サーボの ID を確かめます。

![3D の手（模擬データ）](images/hand3d.png)

- マウスで回転、ホイールで拡大・縮小できます。右の数字は、手首を原点とした指先の位置と向きです（[詳しい説明](#3d-の手)）。
- 閉じたウィンドウは、**3D hand** ボタンで開き直せます。
- スケッチの `MiddlePos` を変えたときは、同じ値を `--middle-pos 3,0,-5,-8,-2,5,-12,0` のように渡します。
- 手がなくても、`--demo hand --hand3d` で画面を試せます。

> SCS0009 で、`ah_demo` とビューアの 3D 表示を実機確認済みです。

### B. AmazingHand の Python サンプルを動かす（servo_bridge）

`servo_bridge` を書き込むと、Teensy が USB のサーボ用アダプタになります。AmazingHand の Python サンプルが、ポート名を変えるだけで動きます。

1. [`sample4_servo_bridge/sample4_servo_bridge.ino`](sample4_servo_bridge/sample4_servo_bridge.ino) を書き込みます。設定は不要です。
2. Arduino IDE の Tools → Port で、Teensy の COM ポートの番号を調べます。
3. Python のライブラリを入れます。
   ```powershell
   python -m pip install rustypot numpy
   ```
4. AmazingHand の Python サンプルをダウンロードします。

   | サーボ | 場所 | 指1本 | 手全体 | 中央位置の調整 |
   |---|---|---|---|---|
   | SCS0009 | [main ブランチの `PythonExample/`](https://github.com/pollen-robotics/AmazingHand/tree/main/PythonExample) | `AmazingHand_FingerTest.py` | `AmazingHand_Demo.py` | `AmazingHand_Hand_FingerMiddlePos.py` |
   | STS3032、HLS3606M | [`Amazing-Hand-Enhanced` ブランチの `PythonExample/`](https://github.com/pollen-robotics/AmazingHand/tree/Amazing-Hand-Enhanced/AmazingHand_Enhanced/PythonExample) | `AmazingHand-Enhanced_FingerTest.py` | `AmazingHand-Enhanced_Demo_R.py` | `AmazingHand-Enhanced_FingerMiddlePos.py` |

   HLS3606M は速度の単位が50倍なので、スクリプトの中の速度を 1/50 にします（そのままだと最高速になります）。
5. スクリプトの `serial_port="COM…"` を、調べた番号に変えて実行します。
   ```powershell
   python AmazingHand_Demo.py
   ```

中央位置の調整で調べた値は、このフォルダのスケッチの `MiddlePos` にそのまま使えます。
**止め方：** Ctrl+C でプログラムを止めます。力が入ったままのときは、USB-C を抜きます。

## サンプル5：センサ＋サーボ

`finger_monitor`：サンプル3 の指の動きをしながら、触覚センサとサーボの値をビューアに表示します。

**使うもの：** 基板、Teensy、組み立てた指1本、触覚センサ（1〜2個）

![センサとサーボの表示（模擬データ）](images/finger_monitor.png)

1. [`sample5_finger_monitor/sample5_finger_monitor.ino`](sample5_finger_monitor/sample5_finger_monitor.ino) を開き、先頭を設定します。
   - [サーボの種類](#サーボの種類の選び方)、`ID_1`、`ID_2`、`MiddlePos_1`、`MiddlePos_2`（サンプル3 と同じ）
   - `PAXINI_GEN`：センサの種類（4 か 3）。使えるのは A（J1）と B（J2）で、2個とも同じ種類です
2. 書き込んで、シリアルモニタを閉じ、ビューアを起動します。
   ```powershell
   .venv\Scripts\python hand_viewer.py
   ```
3. **Finger start/stop** を押すと、指が動き始めます。もう一度押すと、脱力して止まります。
   **押すまで指は動きません。**
4. 指で物を押すと、センサの力とサーボの負荷が一緒に変わります。

| サーボのグラフ | 内容 |
|---|---|
| angle | 角度。実線が現在、点線が目標 |
| load | モーターの出力 [%]。トルクの目安 |
| current | モーターの電流 [mA]。STS3032 と SCS0009 での値の正しさは未確認 |

指がなくても、`--demo` で画面を試せます。
ビューアを使わないときは、シリアルモニタに値が出ます（`m` 開始・停止、`c` ゼロ点合わせ、`s` 状態、`p` 一時停止）。

## ビューアの詳細

[`hand_viewer/hand_viewer.py`](hand_viewer/hand_viewer.py) は、全部のサンプルで共通に使う PC のソフトです。準備の方法は [サンプル2](#1-ビューアを準備する最初の1回だけ) にあります。
Teensy から届いたデータの種類を見て、必要な欄とボタンだけを表示します。

| サンプル | 触覚センサ | サーボのグラフ | 3D の手 | 把持の欄 |
|---|---|---|---|---|
| 2（`paxini_test`） | ○（最大4個） | | | |
| 4（`ah_demo`） | | ○（8個） | ○ | |
| 5（`finger_monitor`） | ○（A、B） | ○（2個） | ○（指1本） | |
| 7・10（`hand_firmware`） | ○（最大4個） | ○（8個） | ○ | ○ |
| 8（`grip_control`） | ○（A、B） | ○（2個） | ○（指1本） | ○ |
| 9（`pinch_control`） | ○（A、B） | ○（4個） | ○（指2本） | ○ |

### 起動のオプション

| オプション | 内容 |
|---|---|
| （なし） | Teensy を自動で探してつなぐ |
| `--port COM5` | ポートを指定する |
| `--demo sensor` / `finger` / `hand` / `grip` / `pinch` | 模擬データで動かす。順に、サンプル2、5、7、8、9 の画面（`--demo` だけなら `finger`） |
| `--gen 4,4,3,0` | 模擬データのセンサ A〜D の種類（4 = GEN4、3 = GEN3、0 = なし） |
| `--taxels "ファイル"` | 測定点の位置の表を指定する。GEN4 と GEN3 を混ぜるときは2回書く |
| `--hand3d` | 3D の手のウィンドウを最初から開く |
| `--original` | 3D の手を、オリジナルの AmazingHand（SCS0009）の寸法で計算する |
| `--rotating-thumb` | 3D の手と模擬データを[親指回転版](#親指回転版で使う)にする |
| `--middle-pos 0,0,3,-2,0,0,0,0` | 3D の手に使う、サーボ 1〜8 の `MiddlePos`。スケッチと同じ値にする |
| `--ros` | ROS 2 から受け取る（[サンプル10](#サンプル10ros-2-から手を動かす)） |

### ボタン

| ボタン | 動作 |
|---|---|
| Connect / Disconnect | 接続・切断。書き込み直しや USB の抜き挿しのあとは、自動でつなぎ直します |
| Recalibrate (zero) | センサのゼロ点合わせ。何も触れていないときに押します |
| Finger start/stop | 動きの開始・停止（サンプル4 の `ah_demo`、サンプル5）。止めると脱力します |
| 3D hand | 3D の手のウィンドウを開く |
| Record CSV | 記録の開始・停止 |
| Freeze view | 表示の一時停止 |
| taxel numbers、shear gain | 測定点の番号の表示、横向きの力の線の長さ |

### 触覚センサの欄

GEN4（85点）と GEN3（52点）は、混ざっていても、それぞれの配置で表示します。
GEN3 の表は `PX6AX-GEN3-DP-S2015-Elite.xlsx` という名前を探します。名前が違えば `--taxels` で指定してください（GEN3 は実物で未確認です）。

測定点の並び順は「センサが返す順 = 表の番号順」と仮定しています。指先の一点を押して、図の同じ場所が反応するか確かめてください。

### 把持の欄

サンプル7〜10 で出ます。**Grip**（把持の開始）、**Release**（解放）、目標の力、PI 制御のゲイン Kp、Ki があります。目標とゲインは、把持中にも変えられます。

グラフは、把持力と目標（点線）、電流の指令です。つまむとき（サンプル7、9、10）は、人差し指と親指それぞれの力と、横から見た2本の指の図も出ます。
この図は、それぞれの指の付け根を原点にしたもので、手の中での実際の位置関係ではありません。位置関係は 3D の手で見ます。

### 3D の手

サーボの角度から計算した指の形を、手首を原点とした3次元の図と数値で表示します。データの来ない指は描きません。指先の短い3本の線は、指先の座標軸です。図は右手で、左手には対応していません。

| | 手首の座標系（右手、mm） | 指先の座標系 |
|---|---|---|
| 原点 | 手首のフランジ（腕に取り付ける面）の中心 | 指先のセンサのパッドの中心 |
| x（赤） | 人差し指から薬指の向き | y × z |
| y（緑） | 手首から指先の向き | 指の向き |
| z（青） | 手の甲の向き | 爪の側（パッドは −z を向く） |

表の `direction` は指の向き（y）、`pad normal` はパッドの向き（−z）を、手首の座標系で表したものです。
指の付け根の位置は、手の CAD のネジ穴から求めました（Enhanced の場合）。

| 指 | 付け根（MCP）[mm] | まっすぐのときの指の向き |
|---|---|---|
| 人差し指 | −24.5、107.2、11.5 | 0、1、0 |
| 中指 | 8.3、101.2、11.5 | 0.052、0.999、0 |
| 薬指 | 40.5、90.1、11.5 | 0.122、0.992、0 |
| 親指 | −24.5、34.7、−28.1 | −0.342、0、−0.940（手のひら側） |

> SCS0009 の手で表示を確認しましたが、指先の位置の正確さは測っていません。親指は、2個のサーボの並びを人差し指と同じと仮定しています。
> 違っていると、図の親指の左右の向きが逆になります。

親指回転版（`--rotating-thumb`）では、親指の付け根が回転と一緒に動きます。薄い線が回転の軸で、数値の `rot` が回転の角度です。

自分のプログラムでも、`handlib/hand_model.py` の `HandModel().forward(サーボ8個の角度)` で同じ計算ができます（親指回転版は `HandModel(rotating_thumb=True)`）。

### CSV の中身

**Record CSV** を押すと `hand_viewer/logs/hand_YYYYMMDD_HHMMSS.csv` に保存します。1行が1回分（12 ms）で、届いていないデータの列は空欄です。

| 列 | 内容 |
|---|---|
| `pc_time`、`seq`、`t_us` | PC の時刻、番号、Teensy の時刻 [µs] |
| `A_ok`、`A_Fx_N`、`A_Fy_N`、`A_Fz_N` | センサ A の読み取り成功、合力 [N] |
| `A_t1_fx` … `A_t85_fz` | センサ A の各測定点の生の値（GEN3 は `A_t52_fz` まで） |
| `B_…`、`C_…`、`D_…` | ほかのセンサの同じ項目（使っていないセンサの列はない） |
| `servo_seq`、`phase` | サーボのデータの番号、動作（`stop`、`close`、`open`、`torque off`、`demo`。把持のサンプルでは把持の状態） |
| `S1_id`、`S1_ok`、`S1_torque` | 1個目のサーボの ID、読み取り成功、トルクのオン・オフ |
| `S1_goal_deg`、`S1_pos_deg`、`S1_speed_dps` | 目標と現在の角度 [度、中央から]、速度 [度/秒] |
| `S1_load_pct`、`S1_current_mA`、`S1_volt_V`、`S1_temp_C` | 負荷、電流、電圧、温度 |
| `S2_…` 〜 `S8_…` | 2〜8個目のサーボの同じ項目 |
| `grip_state`、`grip_target_N`、`grip_force_N` | 把持の状態、目標、把持力 |
| `grip_iflex_mA`、`grip_i1_mA`、`grip_i2_mA` | PI 制御の出力、サーボごとの電流の指令 |
| `grip_flex_deg`、`grip_abd_deg`、`grip_kp`、`grip_ki` | 曲げ・左右の角度、ゲイン |
| `grip_f_index_N`、`grip_f_thumb_N`、`grip_tip_index_x_mm` 〜 `grip_tip_thumb_z_mm` | つまむとき：人差し指と親指の力、指先の位置 |

## サンプル6：指先の位置を計算する

`fingertip_monitor`：指を手で動かすと、サーボの角度から計算した関節の角度と指先の位置を、シリアルモニタに表示します。

**使うもの：** 基板、Teensy、組み立てた指1本

1. [`sample6_fingertip_monitor/sample6_fingertip_monitor.ino`](sample6_fingertip_monitor/sample6_fingertip_monitor.ino) を開き、[サーボの種類](#サーボの種類の選び方)、`ID_1`、`ID_2`、`MiddlePos_1`、`MiddlePos_2` を設定します（サンプル3 と同じ）。
   SCS0009 を選ぶと、オリジナルの AmazingHand の寸法で計算します。
2. 書き込んで、シリアルモニタを開きます。サーボは脱力しているので、指を手で動かせます。
3. 1秒に10回、次の値が出ます。
   ```
   サーボの角度 | MCP、PIP、左右の角度 [度] | 指先の x、y、z [mm] | 計算時間
   ```
4. `t` を送ると、その姿勢で固定します。もう一度で脱力します。

位置は指の付け根（MCP）が原点で、y がまっすぐな指の向き、z が手の甲の側、x が1個目のサーボの側です。
[親指回転版](#親指回転版で使う)の設定では、回転、曲げ、PIP の角度と、親指と一緒に回る座標系での指先の位置が出ます。手首から見た位置は、PC の `HandModel(rotating_thumb=True)` で計算できます。

自分のプログラムでも同じ計算ができます。

- **Teensy：** `FingerKinematics.h` を自分のスケッチのフォルダにコピーします。
  ```cpp
  #include "FingerKinematics.h"
  FingerKinematics fk;            // SCS0009 では setup() で fk.useOriginal();
  FingerPose p;
  fk.forward(a1, a2, p);          // サーボの角度 [度] → p.tip[0..2]、p.mcp、p.pip、p.abd
  ```
- **PC：** `handlib` フォルダの [`finger_kinematics.py`](handlib/finger_kinematics.py) を使います。
  ```python
  from finger_kinematics import Finger
  r = Finger().forward(80, -80)   # SCS0009 では Finger.original()。r["tip"]、r["mcp"]、r["pip"]、r["abd"]
  ```

計算の方法と精度は、[技術資料](REFERENCE.ja.md#指先の位置の計算) にあります。

## サンプル7：PC のプログラムから手を動かす

PC の Python プログラムから手全体を動かし、センサとサーボの値を受け取ります。**ROS は使いません。**

サンプル4・5 との違いは、**動きを決めるプログラムがどこにあるか**です。

| | 動きを決めるのは | 動きを変えるには | 使いどころ |
|---|---|---|---|
| `ah_demo`（サンプル4）、`finger_monitor`（サンプル5） | Teensy のスケッチ。動きは決まっている | スケッチを書き直して、書き込む | 動作の確認 |
| `hand_simple.py`（このサンプル） | PC の Python プログラム。Teensy の `hand_firmware` は、指令の通りに動かして値を返すだけ | Python を書き直す。書き込みは不要 | 自分のプログラムを作る出発点 |

**使うもの：** 基板、Teensy、組み立てた手、触覚センサ（つまむ動作は HLS3606M と、人差し指・親指のセンサが必要）

### 手順

1. [`sample7_hand_firmware/sample7_hand_firmware.ino`](sample7_hand_firmware/sample7_hand_firmware.ino) を開き、先頭を設定して書き込みます。書き込んだだけでは、手は動きません（脱力しています）。
   - [サーボの種類](#サーボの種類の選び方)、`Side`、`MiddlePos[8]`（サンプル4 と同じ）
   - `SENSOR_GEN`（サンプル1 と同じ。最初は A、B だけが GEN4）
   - `SENSOR_INDEX`、`SENSOR_THUMB`：人差し指と親指のセンサのコネクタ（0 = A、1 = B）
2. PowerShell で `software\sample7_hand_simple` フォルダに移り、ライブラリを入れます。
   ```powershell
   python -m pip install pyserial numpy
   ```
3. まず、模擬の手で試します。
   ```powershell
   python hand_simple.py --fake
   ```
4. シリアルモニタとビューアを閉じ、手の周りに物がないことを確かめて、実機で動かします。
   ```powershell
   python hand_simple.py
   ```
   [親指回転版](#親指回転版で使う)では、手順 3 と 4 のどちらにも `--rotating-thumb` を付けます。

手を開く → 人差し指と中指を 30° 曲げる → 開く → 人差し指と親指で 1 N、2 N でつまむ → 放す → 脱力、の順に動き、サーボの角度と指先の力を表示します。
SCS0009 と STS3032 では、つまむ動作だけ断られ、ほかは動きます。**止め方：** Ctrl+C を押すと、脱力して終わります。

### 自分のプログラムを作る

[`hand_simple.py`](sample7_hand_simple/hand_simple.py) を書き換えるのが簡単です。`handlib` フォルダの `hand_protocol.py` にある `HandClient` を使います。

```python
from hand_protocol import HandClient, GRIP_PINCH
hand = HandClient().start()                 # "COM5" のようにポートも指定できる。"fake" = 模擬の手
hand.torque([True] * 8)                     # トルクを入れる
hand.move([30, -30, None, None, None, None, None, None], speed_dps=200)   # サーボ1〜8 の角度 [度]。None = 動かさない
hand.servos, hand.sensors, hand.grip        # 最新の値
hand.start_grip(GRIP_PINCH, 1.0)            # 1 N でつまむ（HLS3606M のみ）
hand.release(); hand.close()
```

[親指回転版](#親指回転版で使う)では、親指を回転と曲げの角度で動かせます。

```python
hand.move_thumb(rotation=62, bend=30, speed_dps=120)        # 回転 0〜150°、曲げ 0〜50°
```

`HandClient` とビューアは、同じポートを同時には使えません。書き込んだ `hand_firmware` は、ビューアだけをつないで値を見たり、**Grip** を押したりすることもできます。

## サンプル8：把持力を保つ（HLS3606M）

`grip_control`：指1本で物を押さえ、触覚センサで測った力を目標の値に保ちます。
モーターの電流を指令するので、**HLS3606M だけで動きます**（SCS0009 と STS3032 には、電流で動かすモードがありません）。

**使うもの：** 基板、Teensy、組み立てた指1本（HLS3606M）、その指先の触覚センサ

![把持力の制御（模擬データ）](images/grip_control.png)

1. [`sample8_grip_control/sample8_grip_control.ino`](sample8_grip_control/sample8_grip_control.ino) を開き、先頭を設定して書き込みます。
   - `ID_1`、`ID_2`、`MiddlePos_1`、`MiddlePos_2`（サンプル3 と同じ）
   - `SENSOR`：指先のセンサのコネクタ（0 = A、1 = B）、`PAXINI_GEN`：センサの種類（4 か 3）
2. シリアルモニタを閉じ、ビューアを起動します（`.venv\Scripts\python hand_viewer.py`）。
3. 何も触れていない状態で **Recalibrate (zero)** を押します。
4. 目標の力を小さく（0.5〜1 N）して、柔らかい物を指の前に置き、**Grip** を押します。指がゆっくり閉じ、物に触れると力の制御に変わります。
   **物に触れたとたんに指が開くときは**、**Release** を押し、スケッチの `CURRENT_SIGN` を `-1` にして書き込み直します。
5. 追従が遅いときは Ki を上げ、振動するときは Kp と Ki を下げます。
6. **Release** で放します。

**自動で放す条件：** センサかサーボのデータが途切れる、力が 8 N を超える、指が 85° より閉じる、30秒続く。触れないまま閉じきったときも開き直します。

| 設定（スケッチの先頭） | 初期値 | 意味 |
|---|---|---|
| `targetN`、`Kp`、`Ki` | 1.0 N、80 mA/N、300 mA/N/s | 目標の力とゲイン。ビューアでも変えられる |
| `I_MAX_MA` | 800 mA | 閉じる電流の上限（HLS3606M の最大は約 1.3 A） |
| `F_CONTACT_N` | 0.3 N | 触れたと判断する力 |
| `F_ABORT_N`、`FLEX_LIMIT_DEG`、`GRIP_TIMEOUT_MS` | 8 N、85°、30秒 | 自動で放す条件 |
| `APPROACH_SPEED`、`APPROACH_LIMIT` | 1.5 rad/s、80（520 mA） | 触れるまでの速度と電流の上限 |

指がなくても、`--demo grip` で画面を試せます。シリアルモニタだけでも使えます（`g` 把持、`r` 解放、`F2.0` 目標、`P80` Kp、`I300` Ki、`c` ゼロ点、`s` 状態、`p` 一時停止）。

> サーボではまだ試していません。ゲインは出発点の値です。

## サンプル9：人差し指と親指でつまむ（HLS3606M）

`pinch_control`：人差し指と親指で物をつまみ、力を目標の値に保ちます。サンプル8 と同じく **HLS3606M 専用**です。
**先にサンプル8 を試して、`CURRENT_SIGN` を決めておいてください。**

**使うもの：** 基板、Teensy、組み立てた手（HLS3606M）、人差し指と親指の触覚センサ

![つまむ動作（模擬データ）](images/pinch_control.png)

1. [`sample9_pinch_control/sample9_pinch_control.ino`](sample9_pinch_control/sample9_pinch_control.ino) を開き、先頭を設定して書き込みます。
   - `Side`：1 = 右手、2 = 左手
   - `IDX_1`、`IDX_2`、`THB_1`、`THB_2`：人差し指と親指の ID（1、2、7、8）
   - `IDX_MID_1`、`IDX_MID_2`、`THB_MID_1`、`THB_MID_2`：中央からのずれ [度]（サンプル4 の `MiddlePos` と同じ値）
   - `SENSOR_INDEX`、`SENSOR_THUMB`：センサのコネクタ（0 = A、1 = B）、`PAXINI_GEN`
   - `CURRENT_SIGN`：サンプル8 で決めた値
2. ビューアを起動し、サンプル8 の手順 3〜6 と同じように使います。

2本の指が同時に閉じ、どちらかが物に触れると、親指はその位置で止まり、人差し指が力を調節します。把持力は、2つのセンサの力の平均です。
2本の指先がうまく向かい合わないときは、`IDX_PINCH` と `THB_PINCH_R`（左手は `THB_PINCH_L`）の角度を調整します。
[親指回転版](#親指回転版で使う)では、`THB_PINCH_R` の `thumbBendServo(38)` が曲げ、`thumbRotationServo(62)` が回転の角度です。

手がなくても、`--demo pinch` で画面を試せます。

> サーボではまだ試していません。

## サンプル10：ROS 2 から手を動かす

PC で `hand_bridge` ノードを動かし、ROS 2 のトピックとサービスで手を使います。アームやカメラと組み合わせるときや、rosbag2 で記録するときに向いています。
手を動かすだけなら、サンプル7 のほうが簡単です。

```
Teensy（サンプル7 の hand_firmware）-- USB --> hand_bridge ノード -- トピック・サービス --> 自分のノード、ビューア、RViz、rosbag2
```

**使うもの：** サンプル7 と同じものと、Ubuntu 24.04 ＋ ROS 2 Jazzy（Windows では WSL2）

### 準備

1. [サンプル7](#手順-1) の手順 1 の通りに、`hand_firmware` を Teensy に書き込みます。
2. Windows では、[usbipd-win](https://github.com/dorssel/usbipd-win) で Teensy の USB を WSL2 に渡します（管理者の PowerShell）。
   ```powershell
   usbipd list
   ```
   ```powershell
   usbipd bind --busid 2-3
   ```
   ```powershell
   usbipd attach --wsl --busid 2-3
   ```
   `2-3` は、`list` で調べた Teensy の BUSID に変えます。`bind` は最初の1回だけ、`attach` は挿すたびに行います。
3. Ubuntu で、自分を `dialout` グループに入れて、ログインし直します（ポートを開くため）。
   ```bash
   sudo usermod -aG dialout $USER
   ```
4. パッケージをビルドします。`handlib` フォルダも使うので、リポジトリごと取ってきます。
   ```bash
   mkdir -p ~/eh_ws/src && cd ~/eh_ws/src
   git clone https://github.com/m-va/EnchantingHand
   cd ~/eh_ws && source /opt/ros/jazzy/setup.bash && colcon build
   source install/setup.bash
   ```
5. `MiddlePos` を変えたときは、[`sample10_ros2/enchanting_hand/config/hand.yaml`](sample10_ros2/enchanting_hand/config/hand.yaml) の `middle_pos` を同じ値にします。
   オリジナルの AmazingHand（SCS0009）では `original_hand: true`、[親指回転版](#親指回転版で使う)では `rotating_thumb: true` にします。

### 起動

```bash
ros2 launch enchanting_hand hand.launch.py fake:=true      # 模擬の手（実機なし）
ros2 launch enchanting_hand hand.launch.py                 # 実機
```

別のターミナルから動かします。

```bash
ros2 service call /hand/torque std_srvs/srv/SetBool "{data: true}"        # トルクを入れる
ros2 topic pub --once /hand/joint_commands trajectory_msgs/msg/JointTrajectory \
  "{joint_names: [middle_1, middle_2], points: [{positions: [0.5, -0.5]}]}"     # 中指を曲げる
ros2 service call /hand/grip enchanting_hand_msgs/srv/Grip "{mode: 1, target: 1.5, kp: 0.0, ki: 0.0}"   # つまむ（HLS3606M）
ros2 service call /hand/release std_srvs/srv/Trigger                      # 放す
ros2 service call /hand/torque std_srvs/srv/SetBool "{data: false}"       # 脱力する
```

記録するとき：

```bash
ros2 bag record /hand/joint_states /hand/index/wrench /hand/thumb/wrench /hand/grip_state /tf /tf_static
```

### ビューアで見る

`hand_bridge` を動かしたまま、同じ Ubuntu で実行します（最初の2行は1回だけ）。

```bash
sudo apt install python3-venv
python3 -m venv --system-site-packages ~/eh_venv && ~/eh_venv/bin/pip install pyqtgraph PySide6-Essentials pyserial numpy PyOpenGL
cd ~/eh_ws/src/EnchantingHand
~/eh_venv/bin/python software/hand_viewer/hand_viewer.py --ros
```

サーボの目標、負荷、電圧、温度はトピックにないので、空欄になります。

### トピックとサービス

| 名前 | 型 | 内容 |
|---|---|---|
| `/hand/joint_states` | `sensor_msgs/JointState` | サーボ8個 `index_1` 〜 `thumb_2` の角度 [rad、MiddlePos から]、速度 [rad/s]、電流 [A]（effort の欄） |
| `/hand/<sensor>/wrench` | `geometry_msgs/WrenchStamped` | センサの合力 [N]。`<sensor>` は A から順に `index`、`thumb`、`middle`、`ring`（`hand.yaml` の `sensor_names` で変更） |
| `/hand/<sensor>/taxels` | `enchanting_hand_msgs/Taxels` | 各測定点の生の値 |
| `/hand/grip_state` | `enchanting_hand_msgs/GripState` | 把持の状態、目標、把持力、電流、ゲイン |
| `/diagnostics` | `diagnostic_msgs/DiagnosticArray` | 入力電圧、PD、センサの通信エラーの数 |
| `/tf`、`/tf_static` | | 手首 `hand_wrist` から見た `<指>_tip`（指先）、`<指>_pip`、`<指>_base`（付け根）。座標系は [3D の手](#3d-の手) と同じ。親指回転版の `thumb_base` は親指と一緒に動く |
| `/hand/joint_commands`（受け取る） | `trajectory_msgs/JointTrajectory` | 目標の角度 [rad] と速度 [rad/s]。最後の点だけを使う。親指回転版では `thumb_1` が曲げ、`thumb_2` が回転のサーボ |
| `/hand/torque`（サービス） | `std_srvs/SetBool` | サーボ8個のトルクのオン・オフ |
| `/hand/grip`（サービス） | `enchanting_hand_msgs/Grip` | 把持の開始。モード（0 指1本、1 つまむ）、目標 [N]、Kp、Ki（0 = 変えない）。把持中は目標とゲインの変更 |
| `/hand/release`、`/hand/recalibrate`（サービス） | `std_srvs/Trigger` | 解放、センサのゼロ点合わせ（把持していないときだけ） |

> WSL2 の模擬の手でだけ確認しています。センサの力の軸と指先の座標系の向きが合うかも未確認です。

---

通信の形式、サーボの違い、計算の方法などは [技術資料](REFERENCE.ja.md) にあります。

[← トップページ](../README.ja.md)
