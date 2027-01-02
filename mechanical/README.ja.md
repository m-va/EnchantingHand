[English](README.md) | 日本語　[← トップページ](../README.ja.md)

# メカ：3D プリント部品

親指の付け方が違う、2つの版があります。図か名前をクリックすると、部品と組み立ての説明に進みます。

<table>
<tr>
<th width="50%"><a href="FIXED_THUMB.ja.md">親指固定版</a></th>
<th width="50%"><a href="ROTATING_THUMB.ja.md">親指回転版（設計中）</a></th>
</tr>
<tr>
<td align="center"><a href="FIXED_THUMB.ja.md"><img src="images/hand_fixed_thumb.png" alt="親指固定版の完成イメージ" width="273"></a></td>
<td align="center"><a href="ROTATING_THUMB.ja.md"><img src="images/hand_rotating_thumb.png" alt="親指回転版の完成イメージ" width="380"></a></td>
</tr>
<tr valign="top">
<td>親指の配置は AmazingHand と同じです。基板を載せる手のひらの部品と、触覚センサを付けられる細い指に替えます。</td>
<td>親指が付け根から大きく回り、中指と薬指にも届きます。手を開くと手のひらが平らになります。</td>
</tr>
</table>

図はどちらも AmazingHand Enhanced 用で、4本とも細い指です。オリジナルの AmazingHand 用の親指固定版も同じ指で、指の開きだけが少し違います。

**[指の部品と組み立て](FINGER.ja.md)**：2つの版で共通の指です。

**[3D で動かす](https://m-va.github.io/EnchantingHand/?lang=ja)**：2つの版を切り替えて、指の動きをスライダで見られます。

## 比較

| | 親指固定版 | 親指回転版 |
|---|---|---|
| 状態 | 公開版。2027年1月1日に形を変え、**まだ印刷も組み立てもしていません** | 設計中。**印刷も組み立てもしていません** |
| 使える手 | AmazingHand Enhanced、オリジナルの AmazingHand | AmazingHand Enhanced（右手） |
| サーボの数 | 8 | 8 |
| 親指の動き | 曲げ、横振り | 付け根の回転（0〜150°）、曲げ |
| 親指を曲げる力 | サーボ2個分 | サーボ1個分。**親指固定版の約半分** |
| 親指の長さ | AmazingHand と同じ | 20 mm 短い |
| 親指が届く指 | 人差し指 | 人差し指、中指、薬指 |
| 指の付け根 | 球状のカバー | 球状のカバー |
| 追加で要るもの | 細い指のネジ | 細い指のネジ、ベアリング1個、M4 皿ネジなど |

![親指を薬指へ近づけたところ。左が親指固定版、右が親指回転版](images/thumb_to_ring.png)

親指を薬指へ近づけたところです（左：固定、右：回転）。親指固定版の親指は、中指と薬指には届きません。親指回転版の親指は、人差し指、中指、薬指のどれにも接触できます（寸法からの計算）。

親指固定版は、サーボ2個で親指を曲げます。親指回転版は、2個のうち1個を付け根の回転に使うので、曲げるのは1個だけです。

2つの版は手のひらの部品が違うので、混ぜて使えません。

## ライセンス

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)。Pollen Robotics の [AmazingHand](https://github.com/pollen-robotics/AmazingHand)（CC BY 4.0）の部品を改変したものです。

---

[← トップページ](../README.ja.md)
