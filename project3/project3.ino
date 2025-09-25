const int sensorPin = A0;
const float baselineTemp = 25.0;

void setup() {
    Serial.begin(9600);
    for (int pinNumber = 2; pinNumber < 5; ++pinNumber) {
        pinMode(pinNumber, OUTPUT);
        digitalWrite(pinNumber, LOW);
    }
}

void loop() {
    int sensorVal = analogRead(sensorPin);
    float voltage = (sensorVal / 1024.0) * 5.0;
    float temperature = (voltage - .5) * 100;
    logValueVoltageAndTemperature(sensorVal, voltage, temperature);
    digitalWrite(2, temperature > baselineTemp + 2);
    digitalWrite(3, temperature > baselineTemp + 4);
    digitalWrite(4, temperature > baselineTemp + 6);
    delay(1);
}

void logValueVoltageAndTemperature(int value, float voltage, float temperature) {
    Serial.print("Sensor Value: ");
    Serial.print(value);
    Serial.print(", Volts: ");
    Serial.print(voltage);
    Serial.print(", degrees C: ");
    Serial.println(temperature);
}
