[English](README.md) | 日本語　[← 電気](../README.ja.md)

# サーボ制御専用の基板 v0.5

サーボ8個を動かすための基板です。触覚センサも使う場合は、[手のひら基板 v0.7](../README.ja.md) を使ってください。

> **J1/J2 には何も挿さないでください。** 配線に誤りがあり、触覚センサが壊れるおそれがあります。

## 動作確認

AliExpress で買った AmazingHand の完成品を v0.5 の基板につなぎ、サンプルプログラムで動くことを確認しました。

[<img src="demo_v05.webp" width="270" alt="v0.5 の基板で AmazingHand が動く様子">](https://www.youtube.com/shorts/S_v_wuMXwpk)

上の画像は30秒の全編です（音声なし）。なめらかな動画は [YouTube](https://www.youtube.com/shorts/S_v_wuMXwpk) で見られます。基板に USB-C の電源を挿すと、Teensy だけで手が動きます。基板は、見えるように手の外に出しています。

製造用の枠が付いた基板は、枠を折って外してから使います。付いたままでは、USB-C のケーブルが挿さりません。外し方は説明書にあります。

## ファイル

| ファイル | 内容 |
|---|---|
| [`manual_v05.pdf`](manual_v05.pdf) | 説明書（枠の外し方、電源の確認、はんだ付け、サーボの接続、組み込み） |
| [`schematic_v05.pdf`](schematic_v05.pdf) | 回路図 |
| [`R-Hand_Plate_pcb_v05board.stl`](R-Hand_Plate_pcb_v05board.stl) | オリジナルの AmazingHand（右手）に v0.5 を付けるときの Hand_Plate。Pollen Robotics の AmazingHand の部品を改変したもの（CC BY 4.0） |

ほかの印刷部品は [`mechanical/palm/`](../../mechanical/palm/)、スケッチは [`software/`](../../software/README.ja.md) のものを使います。

AmazingHand 本体は、部品を集めて自作するほかに、組み立て済みの完成品が AliExpress で2万円程度で買えます（2026年12月時点の目安）。印刷部品は右手用だけなので、右手用か、サーボが SCS0009 かを確認してください。
