
#include <MIDIUSB.h>

// ===== ピン設定 =====
const int RELAY1 = 5;
const int RELAY2 = 6;

// ===== 時間設定（ms） =====
const unsigned long TIMEOUT = 5000;
const unsigned long BLINK_HOLD = 400;
const unsigned long STANDBY_DELAY = 200;

// ===== 状態管理 =====
unsigned long lastPing = 0;
unsigned long recordOffTime = 0;
unsigned long recordOnTime = 0;

bool connected = false;
bool recordLED = false;
bool playLED = false;
bool standby = false;

byte zone = 0xFF;
int currentState = -1;

// ===== リレー出力 =====
void updateRelay() {
  int state = 0;

  if (connected) {
    if (recordLED && playLED) {
      state = 2;
    } else if (standby && !playLED) {
      state = 1;
    }
  }

  if (state == currentState) {
    return;
  }

  // 両方を一度OFFにする
  digitalWrite(RELAY1, LOW);
  digitalWrite(RELAY2, LOW);

  if (state == 2) {
    digitalWrite(RELAY1, HIGH);
  } else if (state == 1) {
    digitalWrite(RELAY2, HIGH);
  }

  currentState = state;

  if (Serial && Serial.availableForWrite() >= 32) {
    if (state == 2) {
      Serial.println("STATE: RECORDING");
    } else if (state == 1) {
      Serial.println("STATE: STANDBY");
    } else {
      Serial.println("STATE: OFF");
    }
  }
}

// ===== 通信途絶の監視 =====
void checkTimeout() {
  if (connected && millis() - lastPing >= TIMEOUT) {
    connected = false;
    recordLED = false;
    playLED = false;
    standby = false;
    zone = 0xFF;

    updateRelay();
  }
}

// ===== 録音待機状態の判定 =====
void checkStandby() {
  if (!connected || playLED) {
    standby = false;
    return;
  }

  // 200ms以上連続してONなら録音待機
  if (recordLED) {
    if (millis() - recordOnTime >= STANDBY_DELAY) {
      standby = true;
    }
  }

  // 短いOFF信号は点滅として吸収
  if (!recordLED && standby) {
    if (millis() - recordOffTime >= BLINK_HOLD) {
      standby = false;
    }
  }
}

// ===== HUI信号の処理 =====
void processMIDI(midiEventPacket_t rx) {

  // HUI Pingへの応答
  if (rx.byte1 == 0x90 &&
      rx.byte2 == 0x00 &&
      rx.byte3 == 0x00) {

    lastPing = millis();
    connected = true;

    midiEventPacket_t reply = {
      0x09, 0x90, 0x00, 0x7F
    };

    MidiUSB.sendMIDI(reply);
    MidiUSB.flush();

    return;
  }

  if (!connected || rx.byte1 != 0xB0) {
    return;
  }

  // ゾーン選択
  if (rx.byte2 == 0x0C) {
    zone = rx.byte3;
    return;
  }

  if (rx.byte2 != 0x2C || zone != 0x0E) {
    return;
  }

  switch (rx.byte3) {

    // 録音LED ON
    case 0x45:
      if (!recordLED) {
        recordOnTime = millis();
      }
      recordLED = true;
      break;

    // 録音LED OFF
    case 0x05:
      if (recordLED) {
        recordOffTime = millis();
      }
      recordLED = false;
      break;

    // 再生LED ON
    case 0x44:
      playLED = true;
      standby = false;
      break;

    // 再生LED OFF
    case 0x04:
      playLED = false;
      standby = false;
      recordOnTime = millis();
      break;

    // 停止LED ON
    case 0x43:
      playLED = false;
      recordLED = false;
      standby = false;
      break;
  }
}

// ===== 初期設定 =====
void setup() {
  digitalWrite(RELAY1, LOW);
  digitalWrite(RELAY2, LOW);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);

  Serial.begin(115200);

  updateRelay();
}

// ===== メインループ =====
void loop() {
  checkTimeout();

  midiEventPacket_t rx = MidiUSB.read();

  if (rx.header != 0) {
    processMIDI(rx);
  }

  checkStandby();
  updateRelay();
}
