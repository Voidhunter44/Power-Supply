#include <Arduino.h>
#include <Wire.h>

constexpr int outArm = 10;
constexpr uint8_t mp = 0x60;

bool readMP(uint8_t reg, uint8_t &value) {
  Wire.beginTransmission(mp);
  Wire.write(reg);
  if (Wire.endTransmission(false) || Wire.requestFrom(mp, size_t(1)) != 1) return false;
  value = Wire.read();
  return true;
}

void setup() {
  digitalWrite(outArm, LOW);
  pinMode(outArm, OUTPUT);
  Serial.begin(115200);
  Wire.setSDA(4);
  Wire.setSCL(5);
  Wire.begin();
  Wire.setClock(100000);
  Wire.setTimeout(8, true);
}

void loop() {
  if (Serial) {
    uint8_t maker, part, status;
    if (!readMP(0x27, maker) || !readMP(0x28, part) || !readMP(0x09, status)) {
      Serial.println("MP8859 not answering");
    } else if (maker != 0x09 || part != 0x58) {
      Serial.println("Wrong chip ID");
    } else if (status & 0x60) {
      Serial.println("Regulator hot");
    } else if (status & 0x80) {
      Serial.println("Regulator ready, output disabled");
    } else {
      Serial.println("Waiting for regulator");
    }
  }
  delay(250);
}
