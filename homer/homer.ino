#include <Servo.h>

const int leftPin = A0;
const int rightPin = A1;
const int servoPin = 3;
Servo servo;
int angle = 0;

void setup() {
    Serial.begin(9600);
    servo.attach(servoPin);
}

void loop() {
    if (millis() < 5000) {
        servo.write(angle);
        return;
    }
    int leftValue = analogRead(A0);
    delay(3);
    int rightValue = analogRead(A1);
    delay(3);
    Serial.print(leftValue);
    Serial.print(" ");
    Serial.print(rightValue);

    if (leftValue > rightValue + 10) {
        Serial.println(" turn left");
        --angle;
    }
    if (rightValue > leftValue + 10) {
        Serial.println(" turn right");
        ++angle;
    }
    if (angle > 180)
        angle = 180;
    if (angle < 0)
        angle = 0;
    Serial.print("angle ");
    Serial.println(angle);
    servo.write(angle);
    delay(3);
}
