# HUI Communication Test Tools

## 概要

Pro Toolsが利用できない開発環境においても、
ArduinoのUSB MIDI通信およびHUI信号処理を検証するため、
SwiftとCoreMIDIを使用したテストツールを開発しました。

## 開発環境

- macOS
- Swift
- Foundation
- CoreMIDI
- Arduino Pro Micro (ATmega32U4)
- MIDIUSB Library

## テストプログラム一覧

| ファイル | 検証内容 | 所要時間の目安 |
| --- | --- | --- |
| midi_test.swift | USB MIDI基本通信 | 1秒 |
| hui_test.swift | HUI Ping送信 | 1秒 |
| hui_full_test.swift | 録音状態・通信途絶 | 21秒 |
| hui_slow_test.swift | 導通確認・目視検証 | 81秒 |
| hui_long_test.swift | 連続録音模擬試験 | 15分 |

## 実行方法

リポジトリのルートディレクトリから実行します。

    swift tests/midi_test.swift
    swift tests/hui_test.swift
    swift tests/hui_full_test.swift
    swift tests/hui_slow_test.swift
    swift tests/hui_long_test.swift

## 通信処理

CoreMIDIを使用して接続済みのMIDIデバイスを検索し、
デバイス名に「Pro Micro」を含む機器を通信先として選択します。

MIDIメッセージはMIDIPacketListに格納し、
MIDISendを使用して送信します。

## HUIメッセージ

本プロジェクトで使用した主な信号を以下に示します。

| メッセージ | 用途 |
| --- | --- |
| 90 00 00 | HUI Ping |
| 90 00 7F | ArduinoからのPing応答 |
| B0 0C 0E | トランスポートゾーン選択 |
| B0 2C 45 | 録音LED ON |
| B0 2C 05 | 録音LED OFF |
| B0 2C 44 | 再生LED ON |
| B0 2C 04 | 再生LED OFF |
| B0 2C 43 | 停止LED ON |

## 状態遷移試験

| 試験 | 模擬状態 | CH1 | CH2 |
| --- | --- | --- | --- |
| TEST 1 | 停止 | OFF | OFF |
| TEST 2 | 録音待機 | OFF | ON |
| TEST 3 | 録音中 | ON | OFF |
| TEST 4 | 停止 | OFF | OFF |
| TEST 5 | 録音中 | ON | OFF |
| TEST 6 | 通信途絶 | OFF | OFF |

通信途絶試験ではPingの送信を停止し、
ファームウェアのタイムアウト処理を確認します。

## 長時間動作試験

1秒間隔でPingを900回送信し、
約15分間の録音状態を模擬します。

確認項目：

- リレーのON状態の維持
- 意図しない状態遷移の有無
- 試験終了時のリレーOFF
- 異常発熱や異臭の有無

## 検証結果

初期開発時の模擬通信試験では、
録音状態の切り替え、通信途絶時の自動OFF、
15分間の連続録音模擬試験に成功しました。

## 注意事項・制約

- テスト時はPro Toolsを終了してください。
- キューランプなどの外部負荷を切り離して実施してください。
- 接続先のMIDIデバイスを事前に確認してください。
- MIDISendのstatusが0であることは送信処理の成功を示します。
- Arduino側の受信やリレー動作は別途確認が必要です。
- 本ツールはHUIの一部の信号を再現するものであり、
  HUIプロトコル全体を再現するものではありません。
- 自動合否判定ではなく、目視・導通・ログによる検証を行います。
- 実際の録音待機時の点滅信号や複雑な状態遷移は、
  Pro Toolsを使用した追加検証が必要です。
- テスト結果は使用するファームウェアのバージョンに依存します。
