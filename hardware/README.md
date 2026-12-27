# ハードウェア製作記録

ウキヨネスタジオ向けに受託開発した、
Pro Tools連動型キューランプ自動制御装置の
ハードウェア製作工程を紹介します。

[使用部品・工具一覧](./parts-list.md)

## 1. 部品の準備

D-SUB9コネクタカバーと
2芯シールドケーブルを準備しました。

<img src="photos/01_connector_cover.jpg" width="300">
<img src="photos/02_shielded_cable.jpg" width="300">

## 2. ケーブルの加工

外側の被覆を除去し、
シールド線と内部の芯線を分離しました。

<img src="photos/03_cable_stripping.jpg" width="300">
<img src="photos/04_wire_preparation.jpg" width="300">

## 3. はんだ付けの準備

芯線に予備はんだを施し、
コネクタへの接続作業を進めました。

<img src="photos/05_wire_tinning.jpg" width="400">

## 4. 制御基板の組み立て

Arduino Pro Microと4chリレーモジュールを接続。

USB MIDI経由で受信したHUIメッセージを解析し、
GPIOによってリレーを制御する構成としました。

<img src="photos/06_controller_assembly.jpg" width="400">

## 5. リレー出力側の配線

リレー接点と2芯シールドケーブルを接続し、
AF205Bを制御するための配線を製作しました。

- CH1：録音中のランプ制御
- CH2：録音待機用（将来の拡張用）
- CH3・CH4：未使用

<img src="photos/07_relay_wiring.jpg" width="400">

## 6. 動作検証

- 電源電圧の測定
- 導通・短絡確認
- リレー単体動作試験
- USB MIDI通信試験
- HUI通信模擬試験
- 15分間の連続模擬動作試験
- Pro Toolsを使用した動作試験

## 7. 納品準備

制御装置、接続ケーブル、設置・保守資料を
準備して納品しました。

<img src="photos/08_delivery_preparation.jpg" width="400">

## 8. 今後の改善

専用ケースへの収納、基板の固定、
配線接続部の補強などを検討しています。

## 注意事項

掲載写真は製作途中および納品準備時の記録です。

最終的な絶縁状態や長期信頼性を
保証するものではありません。

USB給電時の実消費電流および
リレー接点の微小負荷における長期信頼性は
未検証です。

設置・配線作業は無給電状態で行い、
給電前に安全性を確認してください。
