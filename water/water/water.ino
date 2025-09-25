const int onSwitch = 2;
const int output = 3;
const int analogDial = 0;

void setup() {
  Serial.begin(9600);
  // put your setup code here, to run once:
  pinMode(onSwitch, INPUT_PULLUP);
  pinMode(output, OUTPUT);
}

void loop() {
  if (digitalRead(onSwitch) == LOW) {
    // Button pressed
    int power = analogRead(analogDial);
    analogWrite(output, power / 4);
    Serial.println(power / 4);
  }
  else {
    // Button off
    analogWrite(output, 0);
    Serial.println("off");
  }
}
