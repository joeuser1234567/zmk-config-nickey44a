<p align="center">
  <img src="nickey44a-logo.png" alt="nickey44a logo" width="720">
</p>

# zmk-config-nickey44a

分割40%ワイヤレス自作キーボード **「Nickey44A」** のZMK Firmware設定リポジトリです。

## Nickey44Aについて

- 44キーのオーソリニア配列を採用した左右分割キーボード
- Bluetooth対応の完全ワイヤレス設計
- Choc v2スイッチ対応のロープロファイル設計
- 単4電池で動作
- ボトムからトッププレートまで6.5mmの薄型設計
- 電池、キースイッチキャップ込で222gの軽量仕上げ

BOOTHでは、キット版と完成品を取り扱っています。

- [Nickey44A キット版](https://potamega.booth.pm/items/8744351)
- [Nickey44A 完成品](https://potamega.booth.pm/items/8744204)

セットアップ、ファームウェアの書き込み、Bluetoothペアリングなどの詳しい手順は、[Nickey44A ビルドガイド](https://nixiy.github.io/nickey-docs/nickey44a/)を参照してください。

---

## 現在のキーマップ

Bluetoothプロファイル1（`BT_SEL 1`）ではWindowsレイヤー、
プロファイル0・2・3・4ではMacレイヤーを使用します。
接続先の切り替え時と、起動時に保存された接続先を読み込んだ際に自動で反映します。

### ポインティングスティックの操作（LPPSブランチ）

スティックを操作するとマウスレイヤーが有効になり、右手側の一番下の3キーが
左から順に左クリック・中クリック・右クリックになります。
中央キーは200ms未満の短押しで中クリック、200ms以上押したままスティックを
操作すると縦スクロールになります。スクロール中は中クリックを送信しません。
中央キーを離すと通常のポインタ移動に戻ります。

スティック入力が1秒間ない場合、または上記3キー以外を押した場合は
マウスレイヤーが解除され、通常のキーマップに戻ります。
従来の数字レイヤー（通常時のEnter長押し）での縦スクロールも使用できます。
これは時間で短押しと長押しを判定する設定で、移動の有無で判定する方式ではありません。

細かな震えを抑えるため、各軸の生の入力値が±5以内なら無視します。
閾値を超えた分だけを移動量として使い、境界付近で急に動かないようにしています。
デッドゾーンは移動速度の倍率より前に適用し、ノイズだけの入力では
マウスレイヤーを有効化・延長しません。調整箇所は
`boards/shields/nickey44a/nickey44a_r.overlay` の `lpps_deadzone` の `threshold` です。

オートマウスレイヤーの起動・延長には、さらに `lpps_auto_mouse` の
`threshold = <3>` を適用します。デッドゾーン適用後・速度倍率適用前の値で判定し、
生の入力値がどちらかの軸で±8を超えたときだけ起動・延長します。
小さな入力を累積して起動することはありません。この追加閾値はカーソル移動量を変更しません。

カーソル移動は押す強さに応じて加速します。各軸のデッドゾーン適用後の値に対し、
倍率を約1倍から2倍まで滑らかに増やし、絶対値16以上では従来と同じ2倍になります。
低速時にゼロ移動と移動を交互に繰り返さないよう、非ゼロ入力は最低1カウント動かします。
小数分は蓄積して移動量を保ちます。
`lpps_acceleration` の `full-speed` を小さくすると、より弱い力で従来の速度に到達します。
スクロールとオートマウスレイヤーの起動判定にはこの加速を適用しません。

![Nickey44A Keymap](keymap-drawer/nickey44a.svg)

---

## ⌨️ キーマップの変更方法 (Keymap Editor)

Web GUIツール **[Keymap Editor](https://nickcoutsos.github.io/keymap-editor/)** を使うと、コードを直接編集せずにブラウザ上でキーマップを変更できます。

1. 本リポジトリを自身のGitHubアカウントに Fork します。
2. [Keymap Editor](https://nickcoutsos.github.io/keymap-editor/)でForkしたリポジトリを選択し、キーマップを編集して保存します。
3. Commit / Push 後、GitHub Actions がファームウェアを自動ビルドします。

Forkの初回設定や詳しい編集手順は、[キーマップの変更方法](https://nixiy.github.io/nickey-docs/guides/keymap/)を参照してください。

> 💡 **コードを直接編集する場合:**  
> リポジトリ内の `config/nickey44a.keymap` を直接編集して Commit / Push することでも変更可能です。

---

## 🛠️ ファームウェアのビルドと書き込み方法 (Flashing)

Keymap Editorでの変更をCommit（または `main` ブランチへPush）すると、GitHub Actions がファームウェアを自動ビルドします。完了後、Actions の最新ワークフローから `firmware` をダウンロードしてください。

書き込みの詳しい手順は、[Firmwareの書き込み方法](https://nixiy.github.io/nickey-docs/guides/firmware/)を参照してください。左右のペアリングや設定リセットについては、[Nickey44A ビルドガイド](https://nixiy.github.io/nickey-docs/nickey44a/)を確認してください。

---

## 📄 ライセンス

This repository is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

### 第三者ライセンス

Nickey44A の昇圧回路は、cormoran 氏が [DYA Dash の回路設計解説](https://note.com/cormoran/n/n1e45fe7471d8) で紹介している、各種保護機能付き昇圧回路を参考にしています。DYA Dash の回路図（`*.kicad_sch`）は MIT License で提供されています。

- Copyright (c) 2025 cormoran
- ライセンス全文: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)
