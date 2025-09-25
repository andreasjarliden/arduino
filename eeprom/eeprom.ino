const int pOE_ = 2;
const int pWE_ = 3;
const int pCE_ = 4;
const int pA0 = 5;
const int pA1 = 6;
const int pIO0 = 7;
const int pIO1 = 8;
const int WRITE_PULSE_WIDTH_uS = 500;

void setup() {
    setupControl();
    setupAddress();
    setupIOForWritingToEeprom();

    Serial.begin(9600);

    delay(10);

    write(0, 3);
    write(1, 2);
    write(2, 1);
    write(3, 0);
    
    delay(1);

    read(0);
    read(1);
    read(2);
    read(3);
}

void setupControl() {
    pinMode(pCE_, OUTPUT);
    digitalWrite(pCE_, HIGH);
    pinMode(pOE_, OUTPUT);
    pinMode(pWE_, OUTPUT);
    digitalWrite(pWE_, HIGH);
}

void setupAddress() {
    pinMode(pA0, OUTPUT);
    pinMode(pA1, OUTPUT);
}

void setupIOForWritingToEeprom() {
    setupIOConnectedMCUPinsAs(OUTPUT);
}

void setupIOForReadingFromEeprom() {
    setupIOConnectedMCUPinsAs(INPUT);
}

void setupIOConnectedMCUPinsAs(int mode) {
    pinMode(pIO0, mode);
    pinMode(pIO1, mode);
}

void write(int address, int data) {
    digitalWrite(pOE_, HIGH);
    digitalWrite(pCE_, LOW);
    writeAddress(address);
    digitalWrite(pWE_, LOW);
    writeData(data);
    delayMicroseconds(WRITE_PULSE_WIDTH_uS);
    digitalWrite(pWE_, HIGH);
}

void writeAddress(int address) {
    digitalWrite(pA0, address & 1);
    digitalWrite(pA1, address & 2);
}

void writeData(char data) {
    digitalWrite(pIO0, data & 1);
    digitalWrite(pIO1, data & 2);
}

void read(int address) {
    setupIOForReadingFromEeprom();
    delay(10);
    digitalWrite(pOE_, LOW);
    writeAddress(address);
    delay(1);
    int data = readData();

    Serial.print("Address: ");
    Serial.print(address);
    Serial.print("Data read: ");
    Serial.print(data);
    Serial.println();
}

char readData() {
    char data = 0;
    data += digitalRead(pIO0) == HIGH ? 1 : 0;
    data += digitalRead(pIO1) == HIGH ? 2 : 0;
    return data;
}

void loop() {
}
