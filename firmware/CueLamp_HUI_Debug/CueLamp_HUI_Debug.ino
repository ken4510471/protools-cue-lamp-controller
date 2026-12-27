#include <MIDIUSB.h>

byte zone = 0xFF;

void setup() {
  digitalWrite(5, LOW);
  digitalWrite(6, LOW);

  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);

  Serial.begin(115200);
}

void loop() {
  midiEventPacket_t rx = MidiUSB.read();

  if (rx.header == 0) return;

  // HUI Ping response
  if (rx.byte1 == 0x90 &&
      rx.byte2 == 0x00 &&
      rx.byte3 == 0x00) {

    midiEventPacket_t reply = {
      0x09, 0x90, 0x00, 0x7F
    };

    MidiUSB.sendMIDI(reply);
    MidiUSB.flush();
    return;
  }

  // Filter Control Change messages
  if (rx.byte1 != 0xB0) return;

  // Track HUI zone
  if (rx.byte2 == 0x0C) {
    zone = rx.byte3;
    return;
  }

  // Filter transport zone messages
  if (rx.byte2 != 0x2C || zone != 0x0E) return;

  // Output timestamp and MIDI bytes
  if (Serial && Serial.availableForWrite() >= 48) {
    Serial.print(millis());
    Serial.print(" ms | RX: ");

    printHex(rx.byte1);
    Serial.print(" ");

    printHex(rx.byte2);
    Serial.print(" ");

    printHex(rx.byte3);
    Serial.println();
  }
}

void printHex(byte value) {
  if (value < 0x10) Serial.print("0");
  Serial.print(value, HEX);
}
