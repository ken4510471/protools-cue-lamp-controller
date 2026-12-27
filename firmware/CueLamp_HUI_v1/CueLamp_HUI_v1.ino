#include <MIDIUSB.h>

const int RELAY1 = 5;
const int RELAY2 = 6;

const unsigned long TIMEOUT = 5000;

unsigned long lastPing = 0;

bool connected = false;
bool recordLED = false;
bool playLED = false;

byte zone = 0xFF;

int currentState = -1;

// リレー制御
void updateRelay() {
  int state = 0;

  if (connected && recordLED) {
    state = playLED ? 2 : 1;
  }

  if (state == currentState) {
    return;
  }

  // 一度両方OFFにする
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

// 通信途絶の確認
void checkTimeout() {
  if (connected && millis() - lastPing >= TIMEOUT) {
    connected = false;
    recordLED = false;
    playLED = false;
    zone = 0xFF;

    updateRelay();

    if (Serial && Serial.availableForWrite() >= 32) {
      Serial.println("HUI: TIMEOUT");
    }
  }
}

void setup() {
  digitalWrite(RELAY1, LOW);
  digitalWrite(RELAY2, LOW);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);

  Serial.begin(115200);

  updateRelay();
}

void loop() {
  checkTimeout();

  midiEventPacket_t rx = MidiUSB.read();

  if (rx.header == 0) {
    return;
  }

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
  }

  // HUI LED信号の解析
  else if (connected && rx.byte1 == 0xB0) {

    if (rx.byte2 == 0x0C) {
      zone = rx.byte3;
    }

    else if (rx.byte2 == 0x2C && zone == 0x0E) {

      switch (rx.byte3) {
        case 0x45:
          recordLED = true;
          break;

        case 0x05:
          recordLED = false;
          break;

        case 0x44:
          playLED = true;
          break;

        case 0x04:
          playLED = false;
          break;

        case 0x43:
          playLED = false;
          recordLED = false;
          break;
      }
    }
  }

  updateRelay();
}