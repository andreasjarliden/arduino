#include <Wire.h>

void writeByteToRegister(char value, char register) {
  Wire.beginTransmission(32);
  Wire.write(register); // IOCON
  Wire.write(value);
  int rc = Wire.endTransmission();
  if (rc) {
    Serial.print("endTransmission returned error writing ");
    Serial.print((int)value);
    Serial.print(" to register ");
    Serial.print(register);
    Serial.print(" code ");
    Serial.println(rc);
  }
}

void setup() {
  Wire.begin();
  Serial.begin(9600);

  writeByteToRegister(0x00, 0x00); // IODIRA
  writeByteToRegister(0x80, 0x14); // MSB in OLATA
}

void loop() {
#if 0
  static int count = 0;
  Wire.beginTransmission(32);
  Wire.write(10); // GPIOA
  char b = count++ % 2 ? 255 : 0;
  Wire.write(b); // All outputs
  Wire.endTransmission();
  Serial.println((int)b);  
  delay(1000);
#endif
}
