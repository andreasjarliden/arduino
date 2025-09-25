int switchState;
int greenPin = 3;
int red1Pin = 4;
int red2Pin = 5;
int switchPin = 2;

void setup() {
  pinMode(greenPin, OUTPUT);
  pinMode(red1Pin, OUTPUT);
  pinMode(red2Pin, OUTPUT);
  pinMode(switchPin, INPUT);
}

void loop() {
    switchState = digitalRead(2);
    if (switchState == LOW) {
        digitalWrite(greenPin, HIGH);
        digitalWrite(red1Pin, LOW);
        digitalWrite(red2Pin, LOW);
    }
    else {
        digitalWrite(greenPin, LOW);
        setRedState(0);
        setRedState(1);
    }
}

void setRedState(int phase) {
    digitalWrite(red1Pin, phase);
    digitalWrite(red2Pin, !phase);
    delay(250);
}
