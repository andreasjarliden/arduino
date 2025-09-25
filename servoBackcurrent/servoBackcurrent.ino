#include <Servo.h>

Servo servo;

void setup() {
    Serial.begin(9600);
    servo.attach(2);
    servo.write(0);
    delay(1000);
    int start = millis();
    servo.write(180);
    int stop = millis();
    Serial.print("Time for servo.write(180): ");
    Serial.println(stop - start);
    int values[30];
    for (int i = 0; i < 30; ++i) {
        values[i] = analogRead(2);
        delay(3);
    }
    for (int i = 0; i < 30; ++i) {
        Serial.println(values[i]);
    }
}

void loop() {}
