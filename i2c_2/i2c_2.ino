#include <Wire.h>

void writeByteToRegister(char value, char reg) {
  Wire.beginTransmission(0x20);
  Wire.write(reg);
  Wire.write(value);
  int rc = Wire.endTransmission();
  if (rc) {
    Serial.print("endTransmission returned error");
    Serial.println(rc);
  }
}

void setup() {
  Wire.begin();
  Serial.begin(9600);

  delay(30);
  const char IODIRA = 0;
  const char IODIRB = 1;
  const char GPIOA = 0x12;
  const char GPIOB = 0x13;
  const char ALL_OUTPUTS = 0x00;
  writeByteToRegister(ALL_OUTPUTS, IODIRA);
  /* writeByteToRegister(ALL_OUTPUTS, IODIRB); */
  writeByteToRegister(0xFF, GPIOA);
  /* writeByteToRegister(0xFF, GPIOB); */
  Serial.print("Done\n");
}

void loop() {
}
