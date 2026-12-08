[English](README.md) | 日本語　[← トップページ](../README.ja.md)

# ソフト（ソフトウェア編）

手のひら基板の Teensy 用と PC 用のプログラムです。触覚センサの確認用プログラムとビューア、AmazingHand のサーボのサンプル、
把持の制御、PC や ROS 2 から手全体を動かすプログラムがあります。

## 使ってみよう

まず、基板と Teensy に、触覚センサや指1本のサーボをつないで動かしてみます（サンプル1、2）。手に組み込む前でも試せます。

### 準備：Teensy の開発環境

1. [Arduino IDE 2](https://www.arduino.cc/en/software) を入れます。
2. File → Preferences → Additional boards manager URLs に次を追加します。
   ```
   https://www.pjrc.com/teensy/package_teensy_index.json
   ```
3. Boards Manager で **Teensy (for Arduino IDE 2.0.4 or later)** をインストールします（1.62.0 で確認）。

### 触覚センサを読む

#### サンプル1：センサの値を文字で見る（paxini_test）

1. [`paxini_test/paxini_test.ino`](paxini_test/paxini_test.ino) を開きます。
   先頭近くの `SENSOR_GEN` に、コネクタごとのセンサを書きます。`4` = GEN4、`3` = GEN3、`0` = 何もつながない。
   **GEN4 と GEN3 を混ぜて使えます。** センサ A（J1）と B（J2）はどの基板にもあり、基板 v0.7 では C（J15）と D（J16）も
   使えるので、最大 4 個です（[GEN4 と GEN3 の混在、最大 4 個](#gen4-と-gen3-の混在最大-4-個)）。
2. Tools → Board → **Teensy 4.0**、Tools → USB Type → **Serial** を選びます。
3. 電源をつなぎます。**USB-C（PD 9 V）をつないだまま**、Teensy の micro-USB を PC につなぎます。
   VIN–VUSB をカットしているので、micro-USB だけでは動きません（[ハードウェア編](../electronics/README.ja.md#4-はんだ付け)）。
4. Upload を押します。初回は Teensy Loader が開くので、必要なら PROG ボタンを押します。

センサは電源を入れた瞬間に通信方式（SPI）を決めます。**センサを抜き挿しするときは電源を切ってください。**
最初はセンサ A（J1）だけをつないで確認し、うまく読めたら残りも挿します（B = J2。v0.7 では C = J15、D = J16）。

Serial Monitor を 115200 baud で開きます。起動時に次のような行が出ます。

```
# Paxini PX6AX test, sensors: A GEN4 (85 taxels) B GEN4 (85 taxels) C GEN4 (85 taxels) D GEN4 (85 taxels)
# commands: 1-4 = taxel dump of A-D, c = recalibrate, ...
# power: VIN_RAW = 9.02 V, PD_PG = LOW (PD OK)
# sensor A: GEN4 ok=0 crc_err=0 no_response=0
```

そのあと、使っているセンサ（`SENSOR_GEN` が 0 でないもの）の合力（単位 N、0.05 N 刻み）が 50 Hz で流れます。Serial Plotter でもそのままグラフになります。

```
A_Fx:0.00 A_Fy:0.05 A_Fz:-1.20 B_Fx:nan B_Fy:nan B_Fz:nan
```

押すと Fz がマイナス方向に変化します。

##### コマンド（入力して Enter）

| 入力 | 動作 |
|---|---|
| `1` … `4` | センサ A … D の全測定点（GEN4 は 85 点、GEN3 は 52 点。Fx Fy Fz の生値）を1回表示（A / B は `a` / `b` でも可） |
| `c` | 全部のセンサを再キャリブレーション（ゼロ点合わせ）。実行中の約1秒は何も触れない |
| `p` | 表示の一時停止 / 再開 |
| `s` | 電源の状態と、センサごとの通信の成功・エラー回数 |
| `B` / `T` | PC ビューア用のバイナリ送信に切り替え / 文字表示に戻す |

##### うまく読めないとき

`nan` が出るセンサは読めていません。`s` で原因を見分けます。

| 増えている数 | 意味 | 確認すること |
|---|---|---|
| `no_response` | センサから返事がない | ケーブルの向き、挿し込み、+5 V。電源を入れ直す |
| `crc_err` | 返事はあるがデータが壊れている | `Paxini.h` 先頭の `PX_SPI_HZ` を `500000` などに下げる。GEN3 を `4` にしている（またはその逆）ときもエラーや変な値になる |

`PD_PG = HIGH` のときは USB-C PD が成立していません（9 V に対応した充電器かモバイルバッテリーか確認してください）。

##### ビューアに送るもの

[PC ビューア](#pc-ビューアpaxini_viewer) をつなぐと、`paxini_test` は文字表示をやめて次のデータを送ります。

| データ | 周期 | ビューアの表示 |
|---|---|---|
| センサ（type 6）：使っているセンサ全部の合力と全測定点、世代 | 12 ms | センサごとの欄（測定点マップ、合力のグラフ） |
| 状態（type 2）：入力電圧、PD、センサごとの通信の回数 | 1 秒 | ウィンドウ下の行 |

サーボのデータは送らないので、サーボのグラフやボタンは出ません。

### 指1本のサーボを動かす

#### サーボの ID を設定する（servo_id）

新品のサーボの ID は、どれも 1 です。指1本の2個のサーボを、1 と 2 にします（手全体では、人差し指 1・2、中指 3・4、薬指 5・6、親指 7・8）。

1. Arduino IDE の Library Manager で **FTServo**（FEETECH 作、2.0.0 でコンパイルを確認）をインストールします。
   古い **SCServo** ライブラリが入っている場合は削除してください（どちらも `SCServo.h` を持つため、ぶつかります）。
2. [`servo_id/servo_id.ino`](servo_id/servo_id.ino) を開き、先頭でサーボの種類を選びます。
   - **SCS0009 の場合**：`// #define SERVO_SCS0009` の先頭の `//` を消します。
   - **STS3032 の場合**：そのままです。
   - **HLS3606M の場合**：`// #define SERVO_HLS3606M` の先頭の `//` を消します。
3. USB-C（PD 9 V）と Teensy の micro-USB をつなぎ、書き込みます（Teensy 4.0、USB Type **Serial**）。
4. サーボを **1個だけ**、基板裏のサーボ用コネクタ J3〜J10 のどれかに挿します（どれに挿しても同じです）。シリアルモニタを開いて Enter を押すと、見つかった ID が出ます。
5. 新しい ID（例：`2`）を入力して Enter を押します。
6. 次のサーボに挿し替えて、4〜5 を繰り返します。

シリアルモニタには、電源（約 9 V か）とサーボ線の確認の結果も出ます。サーボが見つからないときは、表示されるヒントを見てください。

> SCS0009 と旧バージョンの基板で、ID の読み取りを実機で確認しました。ID の変更と、STS3032・HLS3606M はコンパイルまでの確認です。

#### サンプル2：指1本を動かす（ah_finger_test）

人差し指を1本組み立てて（サーボの ID は 1・2。[ID の設定](#サーボの-id-を設定するservo_id)）、Teensy 単独で動かします。閉じる → 開く → 脱力 を繰り返し、
サーボの位置をシリアルモニタに表示します。

1. 2個のサーボを、基板裏のサーボ用コネクタ J3〜J10 のどれかに挿します。8個とも1本の線でつながっているので、どれに挿しても同じです。
2. USB-C（PD 9 V）をつなぎます（サーボは基板の 6 V で動きます）。Teensy の micro-USB も PC につなぎます。
3. [`ah_finger_test/ah_finger_test.ino`](ah_finger_test/ah_finger_test.ino) を開き、先頭でサーボの種類を選びます。
   - **SCS0009 の場合**：`// #define SERVO_SCS0009` の先頭の `//` を消します。閉じる角度は、オリジナルのサンプルと同じ 90° になります。
   - **STS3032 の場合**：そのままです。
   - **HLS3606M の場合**：`// #define SERVO_HLS3606M` の先頭の `//` を消します。
4. 先頭の `ID_1`、`ID_2`（1、2）と `MiddlePos_1`、`MiddlePos_2`（中央からのずれ、度。最初は 0）を確かめて、書き込みます（Teensy 4.0、USB Type **Serial**）。
5. シリアルモニタに、2個のサーボの位置（中央からの角度）が出ます。`no reply` と出るときは、ID とコネクタの挿し込みを確かめてください。

> SCS0009 と旧バージョンの基板で、**実機で動くことを確認しました**。STS3032・HLS3606M はコンパイルまでの確認です。

`ah_finger_test` はシリアルモニタに文字を出すだけで、ビューアには何も送りません（`servo_id` も同じ）。

この先は3つに分かれています。

- **[PC ビューア](#pc-ビューアpaxini_viewer)**：全部のサンプルで共通に使う、データを見るための PC のソフト
- **[ソフトの紹介](#ソフトの紹介)**：プログラムの一覧、ROS 2 を使う・使わない、通信フォーマットなどの参考情報
- **[作業手順](#作業手順)**：サーボのサンプル → 把持の制御 → PC・ROS 2 から手全体を動かす

## PC ビューア（paxini_viewer）

[`software/paxini_viewer/paxini_viewer.py`](paxini_viewer/paxini_viewer.py)

Teensy のスケッチや ROS 2 から届いたデータを、グラフや図で見る PC のソフトです。サンプルごとに分かれてはおらず、
**この 1 つで全部のサンプルを表示します**。届いたデータの種類を見て、必要な欄とボタンだけを出します。
各サンプルの説明には、そのスケッチがビューアに何を送るかを書いています。

![PC ビューア（デモモード、センサ 4 個）](images/paxini_viewer.png)

### インストール

Python 3.10 以降で：

```powershell
cd software/paxini_viewer
python -m venv .venv
.venv\Scripts\pip install -r requirements.txt
```

### 起動

```powershell
.venv\Scripts\python paxini_viewer.py            # Teensy を自動で探して接続
.venv\Scripts\python paxini_viewer.py --port COM5
.venv\Scripts\python paxini_viewer.py --demo     # 実機なしで試す（下の表）
.venv\Scripts\python paxini_viewer.py --ros      # ROS 2 から受け取る（下の「ROS 2 で使う」）
.venv\Scripts\python paxini_viewer.py --demo hand --hand3d   # 3D の手を開く（下の「3D の手」）
```

Teensy につなぐと、ビューアは自動で `B` を送り、スケッチをバイナリ送信に切り替えます。閉じると `T` を送って文字表示に戻します。
スケッチを書き込み直したり、USB を抜き挿ししたりしても、自動でつなぎ直します。

実機がなくても、`--demo` で模擬のデータを流して画面を試せます。

| 起動 | 模擬するスケッチ |
|---|---|
| `--demo`（`--demo finger`） | `paxini_test` と `finger_monitor`（センサと指 1 本のサーボ。Finger start/stop で指が動く） |
| `--demo grip` | `grip_control`（模擬の指と物） |
| `--demo pinch` | `pinch_control`（模擬の人差し指と親指） |
| `--demo hand` | `hand_firmware`（センサ、サーボ 8 個、把持） |
| `--gen 4,4,3,0` を足す | センサ A〜D の世代（4 = GEN4、3 = GEN3、0 = なし）。省略すると全部 GEN4 |

### 届いたデータと、出る欄

| 届くデータ（[通信フォーマット](#通信フォーマットteensy--pc)） | 出る欄とボタン |
|---|---|
| センサ（type 6、古い形式の type 1） | 使っているセンサごとの欄：測定点マップ（指先を真上から見た配置。色と点の大きさ = Fz、線 = Fx/Fy）、合力 Fx/Fy/Fz の数値と直近 10 秒のグラフ。GEN4（85 点）と GEN3（52 点）は混ざっていても、それぞれの配置で表示します |
| 状態（type 2） | ウィンドウ下の行：受信レート（正常なら約 83 フレーム/秒）、取りこぼし、入力電圧、PD の状態、センサごとの通信エラーの回数 |
| サーボ（type 4） | サーボのグラフ（下の表）と **3D hand** ボタン（下の「3D の手」）。把持のデータが来ないスケッチ（`finger_monitor`）では **Finger start/stop** ボタンも出ます |
| 把持（type 5） | 把持の欄（下の「把持の欄」） |
| 文字（type 3） | ログの欄に表示（ゼロ点合わせの完了など） |

どのデータでも使えるボタン：**Recalibrate (zero)**（センサのゼロ点合わせ。何も触れていないときに押す）、**Record CSV**、**Freeze view**（表示の一時停止）。

#### サーボのグラフ

送られてきたサーボ全部（2〜8 個）の、直近 10 秒のグラフです。

| グラフ | 内容 |
|---|---|
| angle [deg] | 現在位置（実線）と目標位置（点線）。サーボの中央からの角度。脱力中は目標なし |
| load [%] | モーターへの出力（PWM の割合、−100〜100 %）。トルクの目安で、指が物を押すと大きくなる |
| current [mA] | モーターの電流。生の値 × 6.5 mA（HLS と STS3215 の単位。STS3032 で同じかは未確認） |

グラフの上の行には、各サーボの電圧と温度も出ます。負荷と電流はモーター側の値なので、リンクやギアの摩擦も含みます。
実際に触れている力は Paxini センサで見てください。

#### 把持の欄

- ボタンと入力：**Grip**、**Release**、目標の力、PI のゲイン Kp、Ki（把持中にも変えられます）。`hand_firmware` の **Grip** はつまむ把持です
- グラフ：把持力と目標（点線）、電流の指令（PI の出力と、サーボごとの指令）
- つまむとき（`pinch_control`、`hand_firmware`）：力のグラフに人差し指と親指の |F| も出ます。
  また、横から見た図（y–z）に人差し指と親指を MCP → PIP → 指先の線で描き、直近 2 秒の指先の軌跡と、指先の x、y、z を表示します。
  スケッチがサーボの角度から `FingerKinematics.h`（サンプル7）で計算した値で、**それぞれの指の座標系**です（手の中での実際の位置関係ではありません）

### 3D の手（手首の座標系）

サーボのデータが届くと、**3D hand** ボタンが出ます。押すと別のウィンドウが開き、サーボの角度から計算した 4 本の指
（MCP → PIP → 指先の線）と、それぞれの指先の位置と向きを、手首を原点とした 3 次元の図と数値で表示します。
マウスで回したり、拡大・縮小したりできます。指先の小さな 3 本の線は指先の座標軸です（x 赤、y 緑 = 指の向き、z 青 = 爪の側）。

![3D の手（模擬の手で、人差し指・中指・薬指を曲げ、親指をつまむ姿勢にしたところ）](images/hand3d.png)

**手首の座標系**（右手、mm）：

| | 内容 |
|---|---|
| 原点 | 手首のフランジ（Wrist_Interface の、腕に取り付ける面）の中心。半径 21 mm に並ぶ 6 本のネジ穴の中心 |
| x | 手のひらを横切る向き。人差し指から薬指の側（親指と反対） |
| y | 手首から指先の向き |
| z | 手の甲の向き（手のひらは −z を向く） |

軸の向きは AmazingHand の手の CAD（R- の部品）と同じで、原点だけを手首に移したものです。

**指先の座標系**（指ごと）：原点は指先の点（Paxini GEN4 のパッドの中心）、y は先端の節が向いている方向（指の向き）、
z は爪の側（パッドは −z を向く）、x = y × z。表の `direction` は y、`pad normal` は −z を手首の座標系で表したものです。

**指の付け根の位置**は、CAD のネジ穴から求めました。人差し指・中指・薬指は Hand_Plate の下に付く指のフレーム
（F1〜F3 の穴）、親指は Wrist_Interface の前の壁の手のひら側に付く指のフレーム（壁の 3 つの穴）です。置いたフレームが
Hand_Plate や Wrist_Interface にめり込まないことは確かめています。指の中の計算はサンプル7 と同じです。

| 指 | 付け根（MCP）[mm] | 指の向き（まっすぐのとき） |
|---|---|---|
| 人差し指 | −24.5、107.2、11.5 | 0、1、0 |
| 中指 | 8.3、101.2、11.5 | 0.052、0.999、0 |
| 薬指 | 40.5、90.1、11.5 | 0.122、0.992、0 |
| 親指 | −24.5、34.7、−28.1 | −0.342、0、−0.940（手のひら側へ） |

- サーボの ID で指を決めます（1・2 人差し指、3・4 中指、5・6 薬指、7・8 親指）。データの来ない指は描きません。
  `finger_monitor` などの指 1 本のスケッチでは人差し指だけ、`pinch_control` では人差し指と親指が出ます。
- USB でつなぐときは、スケッチの `MiddlePos` と同じ値を `--middle-pos` で渡します（例：`--middle-pos 0,0,3,-2,0,0,0,0`。
  サーボ 1〜8 の順）。ROS 2 では、ブリッジノードの `middle_pos` が使われるので不要です。
- オリジナルの AmazingHand では `--original` を付けます（中指と薬指の付け根、手首の面の位置が少し違います）。
- `--hand3d` を付けると、起動と同時にこのウィンドウを開きます。
- 計算は [`handlib/hand_model.py`](handlib/hand_model.py)（Python）にあり、自分のプログラムからも使えます
  （`HandModel().forward(サーボ 8 個の角度)`）。ROS 2 のブリッジノードも同じ計算で TF を出します（サンプル9）。
- PyOpenGL が必要です（`requirements.txt` に入っています）。
- 実機ではまだ確かめていません。とくに、親指の 2 個のサーボのどちらが ID 7 か（今は人差し指と同じ並びと仮定）、
  ほかの指と同じ向きに付いているかは、組み立てた手で確かめてください。違っていたら、図の親指の左右の向きが逆になります。

### 測定点の座標表

測定点の位置は Paxini の製品付属データ（「Coordinates of Taxels」フォルダの `PX6AX-GEN4-DP-S2015-Elite.xlsx`）から読みます。
GEN3 では `PX6AX-GEN3-DP-S2015-Elite.xlsx` という名前を探します（GEN3 の付属データは未確認なので、名前が違えば `--taxels` で指定してください）。
このファイルは Paxini の配布物なので、リポジトリには入れていません。次のどちらかで使えます。

- `paxini_viewer.py` と同じフォルダにコピーする
- `--taxels "<付属データのフォルダ>\PX6AX-GEN4-DP-S2015-Elite.xlsx"` で指定する（GEN4 と GEN3 を混ぜるときは `--taxels` をファイルごとに 2 回）

見つからないときや、表の点数がセンサと合わないときは、測定点を番号順の格子に並べて表示します（位置は実物と違います）。

> 測定点の並び順は「センサが返すデータの順 = 座標表の番号順」と仮定しています。
> 指先の一点を押して、マップ上の同じ場所が反応するか確認してください（「taxel numbers」で番号を表示できます）。

### CSV の中身

**Record CSV** で `logs/paxini_YYYYMMDD_HHMMSS.csv` に保存します。1 行が 1 フレーム（12 ms）で、同じ周期のセンサ、サーボ、把持の値が
1 行に入ります。届いていないデータの列は空欄です。

| 列 | 内容 |
|---|---|
| `pc_time`、`seq`、`t_us` | PC の時刻、フレーム番号、Teensy の時刻（µs） |
| `A_ok`、`A_Fx_N`、`A_Fy_N`、`A_Fz_N` | センサ A の読み取り成功、合力（N） |
| `A_t1_fx` … `A_t85_fz` | センサ A の各測定点の生値（Fx, Fy は −128〜127、Fz は 0〜255）。GEN3 では `A_t52_fz` まで |
| `B_...`、`C_...`、`D_...` | 使っている他のセンサの同じ項目（0 にしたセンサの列はありません） |
| `servo_seq`、`phase` | サーボのデータの周期の番号（`seq` と同じ）、指の動作（`stop`、`close`、`open`、`torque off`） |
| `S1_id`、`S1_ok`、`S1_torque` | サーボの ID、読み取り成功、トルクオン |
| `S1_goal_deg`、`S1_pos_deg`、`S1_speed_dps` | 目標位置と現在位置（中央からの角度）、速度（deg/s） |
| `S1_load_pct`、`S1_current_mA`、`S1_volt_V`、`S1_temp_C` | 負荷（%）、電流（mA、×6.5）、電圧、温度 |
| `S2_...`〜`S4_...` | 2〜4 個目のサーボの同じ項目（`hand_firmware` の 8 個のうち、CSV に入るのは最初の 4 個） |
| `grip_state`、`grip_target_N`、`grip_force_N` | 把持の状態、目標、把持力 |
| `grip_iflex_mA`、`grip_i1_mA`、`grip_i2_mA` | PI の出力、サーボごとの電流の指令 |
| `grip_flex_deg`、`grip_abd_deg`、`grip_kp`、`grip_ki` | 曲げ・左右の角度、ゲイン |
| `grip_f_index_N`、`grip_f_thumb_N`、`grip_tip_index_x_mm` 〜 `grip_tip_thumb_z_mm` | つまむとき：人差し指と親指の \|F\|、指先の位置 |

### ROS 2 で使う

`hand_bridge` ノード（[サンプル9](#サンプル9ros-2-から手全体を動かすhand_firmwareros2)）が動いていれば、
`--ros`（またはポートの一覧の「ROS 2」）で、トピックから同じ画面を表示します。ボタンは ROS 2 のサービスを呼びます。
先に ROS 2 とワークスペースの setup を読み込みます。rclpy のある Python に pyqtgraph と PySide6 が必要です。例：

```bash
sudo apt install python3-venv
python3 -m venv --system-site-packages ~/eh_venv && ~/eh_venv/bin/pip install pyqtgraph PySide6-Essentials
~/eh_venv/bin/python software/paxini_viewer/paxini_viewer.py --ros
```

サーボの目標位置、負荷、電圧、温度は ROS 2 のトピックにないので、このモードでは空欄になります。
起動直後は、トピックが届くまでセンサ A の欄だけが出ることがあります。

## ソフトの紹介

### プログラムの一覧

| サンプル | フォルダ | 内容 |
|---|---|---|
| [ビューア](#pc-ビューアpaxini_viewer) | [`paxini_viewer/`](paxini_viewer/) | PC 用ビューア（Python）。全部のサンプルで共通。センサ（測定点マップ、合力）、サーボ、把持のグラフ、手首の座標系での 3D の手、ゼロ点合わせ、CSV 記録。USB、ROS 2、模擬データ |
| [1](#サンプル1センサの値を文字で見るpaxini_test) | [`paxini_test/`](paxini_test/) | Teensy 4.0 用スケッチ。触覚センサ（最大 4 個、GEN4 と GEN3 の混在可）を SPI で読み、文字表示またはビューア向けに送る |
| [ID の設定](#サーボの-id-を設定するservo_id) | [`servo_id/`](servo_id/) | Teensy 用スケッチ。つながっているサーボの ID を調べ、ID を変える。電源とサーボ線の確認も |
| [2](#サンプル2指1本を動かすah_finger_test) | [`ah_finger_test/`](ah_finger_test/) | Teensy 用スケッチ。指 1 本のテスト（SCS0009、STS3032、HLS3606M）を Teensy 単独で動かす |
| [3](#サンプル3amazinghand-のサンプルを動かすservo_bridgeah_demo) | [`servo_bridge/`](servo_bridge/) | Teensy 用スケッチ。Teensy を USB のサーボ用アダプタにして、AmazingHand の Python サンプルを PC から動かす |
| [3](#サンプル3amazinghand-のサンプルを動かすservo_bridgeah_demo) | [`ah_demo/`](ah_demo/) | Teensy 用スケッチ。AmazingHand Enhanced の手全体のデモを Teensy 単独で動かす |
| [4](#サンプル4指のテストとセンササーボのグラフ表示finger_monitor) | [`finger_monitor/`](finger_monitor/) | Teensy 用スケッチ。指のテストを動かしながら、触覚センサとサーボの位置・負荷・電流をビューアに送り、グラフ表示と CSV 保存 |
| [5](#サンプル5触覚センサを使った把持力の制御grip_controlhls3606m) | [`grip_control/`](grip_control/) | Teensy 用スケッチ。指先センサで測った把持力を、HLS3606M のモーター電流の指令で保つ（PI 制御）。ビューアでグラフ表示と CSV 保存 |
| [6](#サンプル6人差し指と親指でつまむpinch_controlhls3606m) | [`pinch_control/`](pinch_control/) | Teensy 用スケッチ。人差し指と親指でつまむ。親指は位置を保持し、人差し指で 2 つの指先センサの力の平均を目標に保つ |
| [7](#サンプル7サーボの角度から指先の位置を求めるfingertip_monitor) | [`fingertip_monitor/`](fingertip_monitor/) | 指の 2 個のサーボの角度から指先の位置と関節の角度を求める（C++ の `FingerKinematics.h`）。指を動かしながら表示する Teensy 用スケッチ |
| [8](#サンプル8pc-のプログラムから手全体を動かすhand_firmwareros-2-なし) | [`hand_firmware/`](hand_firmware/) | PC のプログラムと ROS 2 用の Teensy スケッチ。サーボ 8 個とセンサ（最大 4 個）を送り、位置・トルク・把持・つまむの指令を受ける |
| — | [`handlib/`](handlib/) | PC のプログラムが共通で使う Python のモジュール（ROS なし）。USB の通信と `HandClient`、模擬の手、指の運動学、テスト |
| [8](#サンプル8pc-のプログラムから手全体を動かすhand_firmwareros-2-なし) | [`examples/`](examples/) | `hand_simple.py`：ROS 2 を使わずに手を読み書きする、いちばん小さな PC のプログラム |
| [9](#サンプル9ros-2-から手全体を動かすhand_firmwareros2) | [`ros2/`](ros2/) | ROS 2 のパッケージ：`enchanting_hand`（ブリッジノード）と `enchanting_hand_msgs` |
| おまけ | [`linkage_viewer/`](linkage_viewer/) | おまけ：指のリンク機構を横から見たシミュレーション（Python、[おまけ：指のリンク機構ビューア](#おまけ指のリンク機構ビューア)） |

### PC から手全体を使う：ROS 2 を使う方法と使わない方法

どちらも同じ Teensy のスケッチ `hand_firmware` と、同じ USB の通信を使います（サンプル8、9）。

| | ROS 2 なし（サンプル8） | ROS 2 あり（サンプル9） |
|---|---|---|
| PC 側 | `handlib/hand_protocol.py`（`HandClient`）を使う自分の Python のプログラム（例：`examples/hand_simple.py`）。ビューアは USB ポートに直接つなぐ | `hand_bridge` ノードだけが USB ポートを開き、他のノードはトピックとサービスで使う。ビューアは ROS 2 から受け取る |
| 必要なもの | Python、pyserial、numpy（Windows、macOS、Linux） | Ubuntu 24.04 ＋ ROS 2 Jazzy（Windows では WSL2） |
| 向いている使い方 | 手軽な確認、自分のスクリプト、Windows | アームやカメラ、MoveIt との組み合わせ、rosbag2 での記録 |

サンプル1〜7 の用途ごとのスケッチは、どちらも使わない簡単なサンプルとして残しています。

### 通信フォーマット（Teensy → PC）

自分でプログラムを書く場合の参考です。`B` を送ったあと、Teensy は次のフレームを送ります。

```
0xA5 0x5A | type (1 byte) | len (2 bytes, little endian) | payload (len bytes) | CRC8
```

CRC8 は type から payload の最後までに対して、センサと同じ方式（初期値 0xFF、表引き）で計算します。

| type | 周期 | payload |
|---|---|---|
| 6 データ | 12 ms（`paxini_test`、`hand_firmware`） | `seq` u32、`t_us` u32、センサの数 u8（4）、続けてセンサ A、B、C、D の順に：世代 u8（4、3、0 = 使わない）、`flags` u8（bit0 合力 OK、bit1 測定点 OK）、Fx Fy Fz int16（0.05 N/LSB）、測定点の数 × (Fx int8, Fy int8, Fz uint8)（GEN4 は 85 点、GEN3 は 52 点、0 はなし）。GEN4 が 4 個で 1061 バイト |
| 1 データ | 12 ms（`finger_monitor`、`grip_control`、`pinch_control`） | 古い形式。センサ A、B（同じ世代）だけ：`seq` u32、`t_us` u32、続けてセンサごとに type 6 から世代のバイトを除いたもの。532 バイト（GEN4）/ 334 バイト（GEN3） |
| 2 状態 | 1 秒 | 入力電圧 mV u16、PD_PG u8、センサごとの ok, crc_err, no_response（u32）（A〜D。type 1 のスケッチは A、B） |
| 3 文字 | 随時 | ASCII のメッセージ（再キャリブレーション完了など） |
| 4 サーボ | 12 ms、各データフレームの直前（`finger_monitor`、`grip_control`、`pinch_control` は 4 個分） | `seq` u32（続くデータフレームと同じ）、`t_us` u32、動作 u8（0 停止、1 閉じる、2 開く、3 脱力）、サーボの数 u8、続けてサーボごとに 14 バイト：ID u8、flags u8（bit0 読み取り OK、bit1 トルクオン、bit2 目標あり）、目標位置・現在位置（2048 が中央、1 回転 4096）・速度（steps/s）・負荷（0.1 %）・電流（生の値）を int16、電圧 u8（0.1 V）、温度 u8（°C） |
| 5 把持 | 12 ms、サーボとデータのフレームの間（`grip_control`、`pinch_control`） | `seq` u32、`t_us` u32、状態 u8（0 待機、1 接近、2 把持、3 解放）、続けて int16：目標・力（0.01 N）、PI の出力・サーボ 1 と 2 の電流指令（mA）、曲げ・左右の角度（0.1°）、Kp（0.1 mA/N）、Ki（0.1 mA/N/s）。`pinch_control` は続けて人差し指と親指の \|F\|（0.01 N）、人差し指と親指の指先 x y z と PIP 軸の中心 x y z（0.1 mm、それぞれの指の座標系、サンプル7 参照。−32768 = なし） |

`hand_firmware`（サンプル8）は、type 4 をサーボ 8 個分送り、type 5 の最後の int16 に把持のモード（0 指 1 本、1 つまむ）を加えます。
また、**PC から**次のフレームを受けます（形式は同じ。組み立ては `handlib/hand_protocol.py`）。

| type | payload |
|---|---|
| 0x10 サーボの目標 | mask u8（bit k = サーボ k+1）、続けてサーボ 1〜8 の目標 int16（MiddlePos からの 0.1°）、速度 u16（°/s、0 = 最高速） |
| 0x11 トルク | mask u8、オンのビット u8 |
| 0x12 把持 | モード u8（0 指 1 本、1 つまむ）、目標 int16（0.01 N）、Kp u16（0.1 mA/N）、Ki u16（0.1 mA/N/s）。0xFFFF = 変えない。把持中は目標・ゲインの変更になる |
| 0x13 解放 | なし |
| 0x14 ゼロ点合わせ | なし（待機中のみ） |

### センサとの通信（参考）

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

#### GEN4 と GEN3 の混在、最大 4 個

GEN4 と GEN3 は、コネクタとピンの並び、SPI のモード、選択のアドレス、読み書きのコマンドが同じで、違うのは合力（アドレスと形式）と
測定点の数だけです。そのため同じ SPI のバスにつなげます。SCK、MOSI、MISO は全部のセンサで共通、CS の 3 本だけがセンサごとで、
MISO を動かすのは選ばれたセンサだけです。
[`Paxini.h`](paxini_test/Paxini.h)（`paxini_test` と `hand_firmware` が使う）はセンサごとに世代（`SENSOR_GEN`）を持ち、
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
- サンプル4〜6 の単機能のスケッチは、今まで通りセンサ A、B（同じ世代、`PAXINI_GEN`）だけを読みます。
- GEN3 の部分は GEN3 のマニュアルに従って書いたもので、実物では試していません。

### サーボの違いと、この基板のサーボ線

**HLS3606M。** Feetech の **HLS3606M** は STS3032 と同じ大きさで、モーターの電流でも動かせます（定電流モード。力の制御に使える）。
サンプル2〜4 の Teensy 用スケッチは、どちらのサーボでも動きます。スケッチの先頭で選びます（サンプル2）。スケッチが吸収している違い（[`BoardServo.h`](ah_demo/BoardServo.h)）：

| | STS3032 | HLS3606M |
|---|---|---|
| ライブラリのクラス（FTServo） | `SMS_STS` | `HLSCL` |
| 位置 | 1 回転 4096 段階、中央 2048 | 同じ |
| 速度の単位 | 1 step/s | 50 steps/s（0.732 rpm） |
| 番地 44 | 目標時間 | 位置モードでは電流の上限、定電流モードでは目標電流（1 あたり 6.5 mA）。スケッチは毎回 `HLS_CURRENT_LIMIT` = 200（1.3 A）を送る |
| 電流の読み取り | ×6.5 mA（仮定） | ×6.5 mA（Feetech のサンプルによる） |

HLS3606M は位置モード（モード 0、出荷時の設定）で使ってください。定電流モード（`EleMode()`）を試したあとは、`ServoMode(id)` で戻します。
Python のサンプル（サンプル3）では、位置はそのまま使えますが、速度は HLS3606M では 50 倍速い指定になります（実際には最高速）。
スクリプトの速度を 50 で割ってください。
HLS への対応は**コンパイルのみ確認で、サーボではまだ試していません**。HLS の現在速度の単位は、目標速度と同じと仮定しています。

**AmazingHand の Arduino サンプルをそのまま使えない理由。** この基板のサーボ線は、送信と受信を 1 本で切り替えて使います。

- Teensy の送信（ピン 1）は、ピン 2 が High の間だけサーボ線に出ます。`Serial1.transmitterEnable(2)` で自動的に切り替わります。
  これがないと何も送られず、サーボは動きません。
- 受信（ピン 0）は常にサーボ線を聞いているので、Teensy が送ったデータがそのまま自分に戻ってきます。
  これを捨てないと、サーボからの返事（位置の読み取りなど）を正しく受け取れません。

### おまけ：指のリンク機構ビューア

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
.venv\Scripts\pip install -r requirements.txt
.venv\Scripts\python linkage_viewer.py                          # ウィンドウで開く
.venv\Scripts\python linkage_viewer.py --rod -4                 # ロッド移動量 -4 mm から始める
.venv\Scripts\python linkage_viewer.py --phi 45 --png out.png   # MCP 45° の図を画像に保存
```

## 作業手順

サンプルは、簡単に試せるものから順に番号を付けています。

| サンプル | 必要なもの |
|---|---|
| 1、2 | 基板、Teensy、触覚センサ、指1本（[使ってみよう](#使ってみよう)） |
| 3 | AmazingHand のサーボ（組み立てた指や手） |
| 4〜7 | センサとサーボの両方（5・6 は HLS3606M が必要） |
| 8・9 | 組み立てた手全体。PC のプログラムか ROS 2 から動かします |

### サーボを動かす

サンプル3 は、[AmazingHand](https://github.com/pollen-robotics/AmazingHand) のサーボのサンプルをこの基板で動かす方法です。
PC から動かす方法（`servo_bridge`）と、Teensy 単独で手全体のデモを動かす方法（`ah_demo`）があります。

> これらのプログラムはコンパイルまで確認済みで、**実機ではまだ試していません**。

この基板は、AmazingHand **Enhanced**（Feetech **STS3032**、または **HLS3606M**）にも、**オリジナルの AmazingHand**（Feetech **SCS0009**）にも使えます。
サーボによって違う手順は、SCS0009・STS3032・HLS3606M の場合に分けて書いています。

**サーボの ID。** AmazingHand と同じく、人差し指 1–2、中指 3–4、薬指 5–6、親指 7–8 です。組み立て前に設定してください
（[サーボの ID を設定する](#サーボの-id-を設定するservo_id)）。
基板のサーボ用コネクタ 8 個は 1 本の線でつながっているので、どのサーボをどのコネクタに挿してもかまいません。

**電源。** サーボは基板の 6 V で動くので、**USB-C（PD 9 V）をつないでください**。
Teensy の micro-USB も PC につなぎます（書き込み用と、PC から動かす方法で使います）。

サーボの種類による違いと、AmazingHand の Arduino サンプルをそのまま使えない理由は、[サーボの違いと、この基板のサーボ線](#サーボの違いとこの基板のサーボ線) を見てください。

#### サンプル3：AmazingHand のサンプルを動かす（servo_bridge、ah_demo）

##### PC から動かす（servo_bridge）

Teensy に [`servo_bridge/servo_bridge.ino`](servo_bridge/servo_bridge.ino) を書き込むと、Teensy が USB のサーボ用アダプタとして働きます
（AmazingHand の説明で使っている Feetech や Waveshare のアダプタと同じ役目）。PC とサーボ線の間でデータを 1 Mbps で中継し、
自分の送信が戻ってきた分は捨てるので、Python のサンプルはポート名を変えるだけで動きます。

1. `servo_bridge/servo_bridge.ino` を Teensy に書き込みます（Teensy 4.0、USB Type **Serial**。[サンプル1](#サンプル1センサの値を文字で見るpaxini_test) と同じ）。
2. Teensy の COM ポートを調べます（Arduino IDE の Tools → Port、またはデバイスマネージャー）。
3. Python のライブラリを入れます（Python 3.10 以上）。
   ```powershell
   python -m venv .venv
   .venv\Scripts\pip install rustypot numpy
   ```
4. AmazingHand の Python サンプルをダウンロードします。
   - **SCS0009 の場合**：main ブランチの [`PythonExample/`](https://github.com/pollen-robotics/AmazingHand/tree/main/PythonExample) から `AmazingHand_FingerTest.py`、`AmazingHand_Demo.py`、`AmazingHand_Hand_FingerMiddlePos.py`。
   - **STS3032 の場合**：`Amazing-Hand-Enhanced` ブランチから
     [`AmazingHand-Enhanced_FingerTest.py`](https://github.com/pollen-robotics/AmazingHand/blob/Amazing-Hand-Enhanced/AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_FingerTest.py)、
     [`AmazingHand-Enhanced_Demo_R.py`](https://github.com/pollen-robotics/AmazingHand/blob/Amazing-Hand-Enhanced/AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_Demo_R.py)、
     [`AmazingHand-Enhanced_FingerMiddlePos.py`](https://github.com/pollen-robotics/AmazingHand/blob/Amazing-Hand-Enhanced/AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_FingerMiddlePos.py)（中央位置の調整用）。
   - **HLS3606M の場合**：STS3032 と同じスクリプトを使います。速度の単位が 50 倍なので、スクリプトの中の速度を 1/50 にします（そのままだと最高速になります）。
5. それぞれのスクリプトのポートを Teensy のものに変えます。
   ```python
   c = Sts3215PyController(  # SCS0009 では Scs0009PyController
           serial_port="COM5",   # <- Teensy のポート
           baudrate=1000000,
           timeout=0.5,
       )
   ```
   baudrate は Teensy 側では使いません（USB のため）。サーボ線は常に 1 Mbps です。
6. 実行します。
   ```powershell
   .venv\Scripts\python AmazingHand-Enhanced_FingerTest.py   # 指 1 本（スクリプト内の ID_1、ID_2 を設定）
   .venv\Scripts\python AmazingHand-Enhanced_Demo_R.py       # 手全体（スクリプト内の MiddlePos と Side を設定）
   ```
   SCS0009 では `AmazingHand_FingerTest.py`、`AmazingHand_Demo.py` を実行します。

Python のプログラムは COM ポートを開いたままにするので、別のスケッチを書き込む前に終了してください。
`servo_bridge` の動作中は、Feetech のサーボと 1 Mbps のシリアルで通信する他の PC ソフト（ID を設定する Feetech の FD ソフトなど）も
同じように使えるはずです（未確認）。

##### Teensy 単独で手全体のデモを動かす（ah_demo）

PC なしで、開閉、広げる、指差し、ピース、チョキ、つまむ などを順に動かします。FTServo は [ID の設定](#サーボの-id-を設定するservo_id) で入れたものです。

- **SCS0009 の場合**：main ブランチの [`ArduinoExample/Amazing_Hand_Demo.ino`](https://github.com/pollen-robotics/AmazingHand/tree/main/ArduinoExample) を、次のように直して使います（**未確認**）。位置の値やポーズはそのまま使えます。
  1. [`BoardServo.h`](ah_demo/BoardServo.h) をスケッチと同じフォルダに写します。
  2. スケッチの `SCSCL sc;` を、次の3行にします。
     ```cpp
     #define SERVO_SCS0009
     #include "BoardServo.h"
     BoardServo sc;
     ```
  3. `Serial1.begin(1000000);` の次の行に `Serial1.transmitterEnable(2);` を足します。
- **STS3032 の場合**：[`ah_demo/ah_demo.ino`](ah_demo/ah_demo.ino) を使います。先頭の `Side`（1 右手、2 左手）、`MiddlePos[8]`、`MaxSpeed`、`CloseSpeed` を設定して書き込みます。
- **HLS3606M の場合**：STS3032 と同じですが、`ah_demo.ino` の先頭の `// #define SERVO_HLS3606M` の `//` を消します。

`MiddlePos` はサーボの中央からのずれ（度）で、Python のサンプルと同じ単位です。`AmazingHand-Enhanced_FingerMiddlePos.py`（PC から動かす方法）で
調べた値をそのまま写せます。速度も Python と同じ rad/s です。

AmazingHand のサンプルからの変更点：

| | AmazingHand の `ArduinoExample/` | このフォルダ |
|---|---|---|
| サーボ | SCS0009（`SCSCL`） | STS3032（`SMS_STS`）、HLS3606M（`HLSCL`）、SCS0009（`ah_finger_test` のみ）、FTServo ライブラリ |
| 位置 | 300° を 1024 段階、中央は 511 前後 | 度で指定（STS3032・HLS3606M は 360° を 4096 段階、中央は 2048） |
| ポーズ・時間・速度 | main ブランチの Arduino 版の値 | Enhanced の Python 版と同じ |
| サーボ線 | `Serial1` のみ | `Serial1.transmitterEnable(2)` と、戻ってきた送信の除去（[`BoardServo.h`](ah_demo/BoardServo.h)） |
| 指のテスト | トルクは入れっぱなし | 毎回の最初にトルクを入れ直す |

`servo_bridge` と `ah_demo` は、ビューアには何も送りません。

自分のスケッチでサーボを動かすときは、`BoardServo.h` を同じフォルダに置き、`BoardServo` を使います（サーボの種類の選び方も同じ）。
`MoveTo()`、`SyncMoveTo()` は、位置をサーボの steps（`servoPos()` で度から変換）、速度を steps/s で指定します。`Update(id)` でサーボの状態を読み、
そのあと `ReadPos(-1)`、`ReadLoad(-1)`、`ReadCurrent(-1)` などで値を取り出します。FTServo のほかの関数（`EnableTorque()`、
HLS3606M の `EleMode()`、`WriteEle()` など）もそのまま使えます。

```cpp
// #define SERVO_HLS3606M
#include "BoardServo.h"
BoardServo sc;

void setup() {
  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);   // この基板では必須
  sc.pSerial = &Serial1;
}
```

### センサとサーボを組み合わせる

サンプル2 の指のテストに、触覚センサを組み合わせたサンプルです。

#### サンプル4：指のテストとセンサ・サーボのグラフ表示（finger_monitor）

[`finger_monitor/finger_monitor.ino`](finger_monitor/finger_monitor.ino) は、サンプル2 の指のテストを動かしながら、
触覚センサと 2 個のサーボの値を [PC ビューア](#pc-ビューアpaxini_viewer) に送るスケッチです。

![finger_monitor をつないだビューア（デモモード）](images/finger_monitor.png)

1. FTServo ライブラリを入れ（[ID の設定](#サーボの-id-を設定するservo_id)）、`finger_monitor/finger_monitor.ino` を開きます。
   サーボの種類を選び（サンプル2）、先頭の `ID_1`、`ID_2`、`MiddlePos_1`、`MiddlePos_2`（`ah_finger_test` と同じ）と `PAXINI_GEN`（4 か 3）を設定します。
2. 書き込みます（Teensy 4.0、USB Type **Serial**）。
3. ビューアを起動します。
4. **Finger start/stop** を押すと、閉じる 3 秒 → 開く 1 秒 → 脱力 3 秒 を繰り返します。もう一度押すと止まります（脱力）。
   ボタンを押すまで指は動きません。

**ビューアに送るもの**（12 ms ごと、状態は 1 秒ごと）：

| データ | ビューアの表示 |
|---|---|
| センサ A、B（type 1。`PAXINI_GEN` の世代） | センサ A、B の欄 |
| サーボ 2 個（type 4）：目標・現在位置、速度、負荷、電流、電圧、温度、指の動作 | [サーボのグラフ](#サーボのグラフ) と **Finger start/stop** ボタン |
| 状態（type 2） | ウィンドウ下の行 |

**Record CSV** では、センサの列に加えてサーボの列（`phase`、`S1_…`、`S2_…`）が入ります（[CSV の中身](#csv-の中身)）。
`python paxini_viewer.py --demo` で、模擬の指で画面を試せます。

ビューアを使わないときは、シリアルモニタに 1 秒に 10 回、まとめた値を表示します
（コマンド：`m` 指の開始・停止、`c` センサのゼロ点合わせ、`s` 状態、`p` 一時停止）。

> コンパイルと、ビューアのデモモード（`--demo`、指の動きを模擬）での確認まで済んでいます。**実機ではまだ試していません**。

#### サンプル5：触覚センサを使った把持力の制御（grip_control、HLS3606M）

[`grip_control/grip_control.ino`](grip_control/grip_control.ino) は、指 1 本で物を掴み、指先の Paxini センサで測った
把持力を目標の値に保つスケッチです。2 個の HLS3606M のモーター電流を指令します（PI 制御、83 Hz）。
**HLS3606M が必要です**（STS3032 には電流で動かすモードがありません）。

![grip_control をつないだビューア（デモモード、模擬の指）](images/grip_control.png)

動作：

1. **接近**（位置モード）：電流の上限を低く（520 mA）して、ゆっくり（1.5 rad/s）閉じる。
2. **接触**：センサの力が 0.3 N を超えたら、2 個のサーボを電流モードに切り替える。
3. **把持**：12 ms ごとに、力の誤差から PI 制御で閉じる電流（0〜800 mA）を計算する。1 個目のサーボに +I、2 個目に −I を送る（指の差動）。
   左右の角度は、2 個に同じ向きの小さな電流を足して、接触したときの角度に保つ。
4. **解放**（ボタン、または安全停止）：電流 0、位置モードに戻して指を開く。

安全停止：センサかサーボのデータが 6 回続けて来ない、力が 8 N を超える、指が 85° より閉じる（物がなくなった）、把持が 30 秒続く。
接触しないまま閉じきった場合は、指を開き直します。

手順：

1. FTServo ライブラリを入れ（[ID の設定](#サーボの-id-を設定するservo_id)）、`grip_control/grip_control.ino` を開いて先頭を設定します。
   `ID_1`、`ID_2`、`MiddlePos_1`、`MiddlePos_2`（`ah_finger_test` と同じ）、`SENSOR`（この指の指先センサ。0 = A/J1、1 = B/J2）、`PAXINI_GEN`。
2. 書き込んで、ビューアを起動します。**Grip**、**Release**、目標の力、PI のゲインが並んだ把持の欄が出ます。
3. **先にセンサのゼロ点を合わせます**（何も触れていない状態で Recalibrate。待機中のみ受け付けます）。
4. 最初は柔らかい物と小さな目標（0.5〜1 N）で試します。**Grip** を押します。
   **把持に入ったとたんに指が開く場合は**、Release を押し、スケッチの `CURRENT_SIGN = -1` にします。
5. 把持中に目標とゲインを変えられます。追従が遅いときは Ki を上げ、振動するときは Kp と Ki を下げます。

| 設定（スケッチの先頭） | 初期値 | 意味 |
|---|---|---|
| `targetN`、`Kp`、`Ki` | 1.0 N、80 mA/N、300 mA/N/s | 初期値。ビューアから変更できる（シリアルモニタでは `F2.0`、`P80`、`I300` + Enter） |
| `I_MIN_MA`、`I_MAX_MA` | 0、800 mA | 閉じる電流の範囲（HLS3606M のロック電流は約 1.3 A） |
| `CURRENT_SIGN` | +1 | 正の電流で指が開く場合は −1 |
| `K_ABD`、`I_ABD_MAX_MA` | 15 mA/deg、300 mA | 左右の角度の保持 |
| `F_CONTACT_N`、`F_ABORT_N`、`FLEX_LIMIT_DEG`、`GRIP_TIMEOUT_MS` | 0.3 N、8 N、85°、30 秒 | 接触の判定と安全停止 |
| `APPROACH_SPEED`、`APPROACH_LIMIT` | 1.5 rad/s、80（520 mA） | 接近 |

**ビューアに送るもの**（12 ms ごと、状態は 1 秒ごと）：

| データ | ビューアの表示 |
|---|---|
| センサ A、B（type 1） | センサ A、B の欄 |
| サーボ 2 個（type 4） | [サーボのグラフ](#サーボのグラフ) |
| 把持（type 5）：状態、目標、把持力、PI の出力、2 個のサーボへの電流の指令、曲げ・左右の角度、Kp、Ki | [把持の欄](#把持の欄)（ボタン、力と電流のグラフ） |
| 状態（type 2） | ウィンドウ下の行 |

**Record CSV** では、サーボの列と把持の列（`grip_…`）が加わります（[CSV の中身](#csv-の中身)）。
`python paxini_viewer.py --demo grip` で、模擬の指と物で画面を試せます。

シリアルモニタのコマンド：`g` 把持、`r` 解放、`F<N>` 目標、`P<値>` Kp、`I<値>` Ki、`c` ゼロ点、`s` 状態、`p` 一時停止。

> コンパイルと、ビューアの模擬動作での確認のみで、**サーボではまだ試していません**。ゲインは出発点の値です。
> 電流モードへの切り替えは、Feetech のサンプルと同じくサーボのモードの設定を書き換えて行います。スケッチは起動時と解放時に位置モードに戻します。

#### サンプル6：人差し指と親指でつまむ（pinch_control、HLS3606M）

[`pinch_control/pinch_control.ino`](pinch_control/pinch_control.ino) は、人差し指と親指で物をつまみ、2 本の指先センサで把持力を制御します。
サンプル5 と同じ考え方で、違いは次の通りです。

1. **接近**：人差し指と親指を同時に閉じます（位置モード、電流の上限は低め）。目標は AmazingHand のつまむポーズ（右手で人差し指 80 / −80、親指 −10 / −80）です。
2. **接触**（どちらかのセンサ）：**親指はその位置で止まり、位置制御のまま保持**します（電流の上限 1.3 A）。**人差し指は電流モード**に切り替わります。
3. **把持力** = 2 つのセンサの力の大きさ |F| = √(Fx² + Fy² + Fz²) の平均です。サンプル5 と同じ PI 制御で、人差し指の閉じる電流を決めます。
   人差し指が先に触れた場合は、物を親指に当たるまで押していきます。
4. **解放**：両方の指を開きます。

![pinch_control をつないだビューア（デモモード、模擬の指）](images/pinch_control.png)

スケッチの先頭の設定（ほかはサンプル5 と同じ）：

| 設定 | 初期値 | 意味 |
|---|---|---|
| `Side` | 1 | 1 右手、2 左手（親指のつまむポーズ） |
| `IDX_1`、`IDX_2`、`THB_1`、`THB_2` | 1、2、7、8 | 人差し指と親指のサーボの ID |
| `IDX_MID_*`、`THB_MID_*` | 0 | 中央位置の補正（度）。`ah_demo` の `MiddlePos` と同じ |
| `SENSOR_INDEX`、`SENSOR_THUMB` | 0（A/J1）、1（B/J2） | それぞれの指先センサをつないだコネクタ |
| `IDX_OPEN`、`IDX_PINCH`、`THB_OPEN`、`THB_PINCH_R`/`_L` | `ah_demo` と同じ | 開いた姿勢とつまむ姿勢（2 個のサーボの角度） |
| `THUMB_HOLD_LIMIT` | 200（1.3 A） | 親指が位置を保持するときの電流の上限 |

**ビューアに送るもの**（サンプル5 との違い）：

| データ | ビューアの表示 |
|---|---|
| サーボ 4 個（type 4。人差し指、親指の順） | [サーボのグラフ](#サーボのグラフ) が 4 個分になる |
| 把持（type 5）に、人差し指と親指の \|F\|、それぞれの指先と PIP 軸の位置（`FingerKinematics.h`、サンプル7）を追加 | [把持の欄](#把持の欄) の力のグラフに 2 本の指の \|F\|、横から見た指の図 |

**Record CSV** では、サーボの列が `S1_…`〜`S4_…` になり、`grip_f_index_N`、`grip_f_thumb_N`、指先の位置の列が加わります。
`python paxini_viewer.py --demo pinch` で、模擬の指で画面を試せます。

> コンパイルと、ビューアの模擬動作での確認のみで、**サーボではまだ試していません**。サンプル5 と同じく、最初に `CURRENT_SIGN` を確認してください。
> つまむポーズで親指と人差し指の指先がうまく向かい合うかは実機しだいです。必要ならポーズを調整してください。

#### サンプル7：サーボの角度から指先の位置を求める（fingertip_monitor）

[`handlib/finger_kinematics.py`](handlib/finger_kinematics.py)（Python）と
[`fingertip_monitor/FingerKinematics.h`](fingertip_monitor/FingerKinematics.h)（C++、Teensy 用）は、
指 1 本の 2 個のサーボの角度から、指先の位置と関節の角度（MCP、PIP、左右）を計算します。

```python
from finger_kinematics import Finger
f = Finger()
r = f.forward(80, -80)       # サーボの角度（MiddlePos からの度。スケッチと同じ）
r["tip"], r["mcp"], r["pip"], r["abd"], r["at_stop"]
```
```cpp
#include "FingerKinematics.h"
FingerKinematics fk;
FingerPose p;
fk.forward(a1, a2, p);       // p.tip[0..2] mm、p.mcp、p.pip、p.abd 度、p.atStop
```

**指の座標系**（mm）：原点はジンバルの中心（MCP）、y はまっすぐな指の方向、z は手の甲の方向（手のひら側が負）、
x は 1 個目のサーボ（ID 1、3、5、7）の側です。指の CAD 部品と同じ座標です。
指先の点は Paxini GEN4 のパッドの中心（まっすぐな指で 0、85、−7）です。別の点にするときは `tip` / `tip0` を変えます。
結果には PIP 軸の中心（`pip_point` / `pipPt`）も入ります。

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

**実機での確認：** [`fingertip_monitor/fingertip_monitor.ino`](fingertip_monitor/fingertip_monitor.ino) はサーボを脱力させます。
指を手で動かすと、シリアルモニタにサーボの角度、関節の角度、指先の位置が 1 秒に 10 回出ます（`t` でトルクのオン・オフ）。
先頭で `ID_1`、`ID_2`、`MiddlePos_1`、`MiddlePos_2` とサーボの種類を設定します。1 回の計算にかかる時間も表示します。
ビューアには何も送りません（指先の位置をビューアで見るのは、サンプル6 と 8 です）。

### 手全体を動かす

どちらも Teensy に同じスケッチ `hand_firmware` を書き込みます（[ROS 2 を使う方法と使わない方法](#pc-から手全体を使うros-2-を使う方法と使わない方法)）。

#### サンプル8：PC のプログラムから手全体を動かす（hand_firmware、ROS 2 なし）

[`hand_firmware/hand_firmware.ino`](hand_firmware/hand_firmware.ino) は、PC のプログラム用の汎用スケッチです。
12 ms ごとにサーボ 8 個とセンサ（最大 4 個）を読んで送ります（[通信フォーマット（Teensy → PC）](#通信フォーマットteensy--pc)）。PC から次の指令を受けます。
- サーボの目標角度（MiddlePos からの度、速度は °/s）
- サーボごとのトルクのオン・オフ
- 把持：指 1 本（人差し指で物を押さえる）か、つまむ（人差し指と親指、サンプル6 と同じ）。目標の力と PI のゲインも指定
- 解放
- センサのゼロ点合わせ

把持は サンプル5、6 と同じ仕組みで、**HLS3606M** が必要です。STS3032 では把持の指令を断り、位置の制御は普通に使えます。
把持中は、把持に使っているサーボへの位置の指令は無視します。**起動時はトルクがオフ**で、PC からオンにします。

スケッチの先頭の設定：サーボの種類（サンプル2）、`SERVO_ID[8]`（1〜8：人差し指 1〜2、中指 3〜4、薬指 5〜6、親指 7〜8）、
`MiddlePos[8]`、`Side`、`SENSOR_GEN`（コネクタ A〜D ごとの世代、サンプル1 と同じ。最初は A、B = GEN4、C、D = 0）、
`SENSOR_INDEX` / `SENSOR_THUMB`（把持に使うセンサ。0 = A/J1、1 = B/J2）、サンプル5 の把持の設定。
シリアルモニタでは、ほかのスケッチと同じ 1 文字のコマンドも使えます（`g` つまむ、`r`、`F2.0`、`P80`、`I300`、`c`、`s`）。

**PC 側：[`handlib/`](handlib/)**（Python、ROS なし。pyserial ＋ numpy）：

| ファイル | 内容 |
|---|---|
| `hand_protocol.py` | フレーム、解読、指令の組み立て、`SerialLink`（USB。書き込みや抜き差しのあと自動で再接続）、`HandClient` |
| `hand_sim.py` | 実機なしで試すための模擬のスケッチ（`FakeHand` = hand_firmware） |
| `finger_kinematics.py` | サーボの角度から指先の位置を求める（サンプル7） |
| `hand_model.py` | 手首の座標系での 4 本の指先の位置と向き（[3D の手](#3d-の手手首の座標系)） |
| `test_hand_protocol.py` | テスト：`python test_hand_protocol.py` |

[`examples/hand_simple.py`](examples/hand_simple.py) はいちばん小さなプログラムです。トルクをオンにして指を 2 本動かし、
1 N、2 N でつまんで放します。その間、状態を 1 秒に 2 回表示します。

```powershell
pip install pyserial numpy
python software/examples/hand_simple.py --port COM5    # 実機なしなら --fake
```
```python
from hand_protocol import HandClient, GRIP_PINCH
hand = HandClient("COM5").start()          # None = Teensy を自動で探す、"fake" = 模擬の手
hand.torque([True] * 8)
hand.move([30, -30, None, None, None, None, None, None], speed_dps=200)   # MiddlePos からの度
hand.start_grip(GRIP_PINCH, 1.0)            # 目標 1 N（HLS3606M）
hand.servos, hand.sensors, hand.grip        # 最新のデータ
hand.release(); hand.close()
```

**ビューアに送るもの**（12 ms ごと、状態は 1 秒ごと）：

| データ | ビューアの表示 |
|---|---|
| センサ（type 6）：`SENSOR_GEN` で使うセンサ全部（最大 4 個、GEN4 と GEN3 の混在可）の合力。測定点は 1 回に 2 個ずつ順番に | 使っているセンサごとの欄 |
| サーボ 8 個（type 4） | [サーボのグラフ](#サーボのグラフ) が 8 個分 |
| 把持（type 5）：サンプル6 と同じ項目と、把持のモード | [把持の欄](#把持の欄)、横から見た指の図 |
| 状態（type 2） | ウィンドウ下の行 |

`HandClient`（自分のプログラム）とビューアは、同じ USB ポートを同時には開けません。どちらか一方を使うか、
ROS 2（サンプル9）を使ってください。`python paxini_viewer.py --demo hand` で、模擬の手で試せます。

> 模擬の手での確認のみで、**実機ではまだ試していません**。

#### サンプル9：ROS 2 から手全体を動かす（hand_firmware、ros2）

```
Teensy（hand_firmware）--USB の通信--> hand_bridge ノード --ROS 2 のトピック・サービス--> 他のノード、ビューア、RViz、rosbag2
```

ROS 2 を使うのは PC のプログラムの間だけです。Teensy は USB の通信のままで、USB ポートを開くのは `hand_bridge` ノードだけです。
データは何個のノード（ビューア、RViz、PlotJuggler、自分の制御プログラム）からでも同時に使えます。
WSL2 の Ubuntu 24.04 ＋ ROS 2 Jazzy で、模擬の手を使って確認しています。

##### 準備
- Ubuntu 24.04 ＋ ROS 2 Jazzy（そのまま、または Windows の WSL2）。
- Windows では、[usbipd-win](https://github.com/dorssel/usbipd-win) で Teensy の USB を WSL2 に渡します（管理者の PowerShell）。
  ```powershell
  usbipd list                          # Teensy の BUSID を調べる
  usbipd bind --busid 2-3              # 最初の 1 回
  usbipd attach --wsl --busid 2-3      # 挿すたびに。WSL では /dev/ttyACM0 になる
  ```
  Ubuntu で `/dev/ttyACM0` を開けるように、自分を `dialout` グループに入れます：`sudo usermod -aG dialout $USER`（ログインし直す）。
- ビルド（パッケージは `software/handlib` を使うので、リポジトリごと取ってきてビルドします）：
  ```bash
  mkdir -p ~/eh_ws/src && cd ~/eh_ws/src
  git clone https://github.com/m-va/EnchantingHand
  cd ~/eh_ws && source /opt/ros/jazzy/setup.bash && colcon build
  source install/setup.bash
  ```

##### 起動
```bash
ros2 launch enchanting_hand hand.launch.py                 # Teensy を自動で探す（port:=/dev/ttyACM0 でも可）
ros2 launch enchanting_hand hand.launch.py fake:=true      # 模擬の手（実機なし）
```
`ros2/enchanting_hand/config/hand.yaml` の `middle_pos` は、スケッチの `MiddlePos` と同じ値にします。

| 名前 | 型 | 内容 |
|---|---|---|
| `/hand/joint_states` | `sensor_msgs/JointState` | サーボ 8 個 `index_1`〜`thumb_2`：MiddlePos からの角度 [rad]、速度 [rad/s]、effort = モーターの電流 [A] |
| `/hand/<sensor>/wrench` | `geometry_msgs/WrenchStamped` | 使っている各センサの合力 [N]。`<sensor>` は `hand.yaml` の `sensor_names`：`index`（A）、`thumb`（B）、`middle`（C）、`ring`（D）。frame_id は `<sensor>_tip`（センサの軸と指先の座標系の向きが合っているかは未確認） |
| `/hand/<sensor>/taxels` | `enchanting_hand_msgs/Taxels` | 各測定点の生の値（GEN4 は 85 点、GEN3 は 52 点） |
| `/hand/grip_state` | `enchanting_hand_msgs/GripState` | 状態、モード、目標、把持力、2 つのセンサの \|F\|、電流、ゲイン |
| `/diagnostics` | `diagnostic_msgs/DiagnosticArray` | 入力電圧、USB-C PD、センサの通信エラーの数（1 Hz） |
| `/tf` | | 手首の座標系 `hand_wrist` の中の `<指>_tip`（指先の位置と向き）、`<指>_pip`。`<指>` は `index`、`middle`、`ring`、`thumb`（[3D の手](#3d-の手手首の座標系)） |
| `/tf_static` | | `hand_wrist` の中の `<指>_base`（指の付け根 = MCP。サンプル7 の指の座標系） |
| `/hand/joint_commands`（購読） | `trajectory_msgs/JointTrajectory` | 最後の点：角度 [MiddlePos からの rad]、速度 [rad/s]（省略可） |
| `/hand/grip`（サービス） | `enchanting_hand_msgs/Grip` | 把持の開始（モード、目標 N、Kp、Ki。0 = 変えない）。把持中は変更 |
| `/hand/release`、`/hand/recalibrate` | `std_srvs/Trigger` | 解放、センサのゼロ点合わせ（待機中のみ） |
| `/hand/torque` | `std_srvs/SetBool` | サーボ 8 個のトルクのオン・オフ |

```bash
ros2 service call /hand/torque std_srvs/srv/SetBool "{data: true}"
ros2 topic pub --once /hand/joint_commands trajectory_msgs/msg/JointTrajectory \
  "{joint_names: [middle_1, middle_2], points: [{positions: [0.5, -0.5]}]}"
ros2 service call /hand/grip enchanting_hand_msgs/srv/Grip "{mode: 1, target: 1.5, kp: 0.0, ki: 0.0}"
ros2 service call /hand/release std_srvs/srv/Trigger
ros2 bag record /hand/joint_states /hand/index/wrench /hand/thumb/wrench /hand/grip_state /tf /tf_static    # 記録
```

**ビューアに送るもの：** Teensy からのデータはサンプル8 と同じで、`hand_bridge` ノードがトピックに直して出します。
ビューアは `--ros` でそのトピックを受け取り、サンプル8 と同じ画面を出します（[ROS 2 で使う](#ros-2-で使う)）。
サーボの目標位置、負荷、電圧、温度はトピックにないので、空欄になります。

> 模擬の手（`fake:=true`）でビルドと動作を確認しています。**実機ではまだ試していません**。

---

[← トップページ](../README.ja.md)
