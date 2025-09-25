void setup() {
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  writeBit(1);
  writeBit(1);
  writeBit(0);
  clockCycle();
}

void writeBit(int value) {
  digitalWrite(3, value);
  clockCycle();
}

void clockCycle() {
  digitalWrite(2, HIGH);
  digitalWrite(2, LOW);
}

void loop() {}
