void setup() {
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i < 100; ++i) {
    Serial.print(i);
    Serial.println("abcdefghijklmnopqrstuvzyz");
  }
  while (!Serial.available());
  byte b = Serial.read();
  Serial.print("Byte read: ");
  Serial.println((int)b);
}

