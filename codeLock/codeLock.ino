const int cols[] = { 2, 7, 4};
const int rows[] = { 8, 6, 5, 3 };
const int redLed = 9;
const int greenLed = 11;
const char rowColsToChar[][3] =
    { { '1', '2', '3' },
      { '4', '5', '6' },
      { '7', '8', '9' },
      { '*', '0', '#' } };
unsigned long lastToggle;
static char lastKey = 0;
static char lastStableKey = 0;
static const unsigned long DEBOUNCE_TIME = 10;
const char password[] = "1234";
int correctKeys = 0;

void setup() {
    for (int i = 0; i < 3; ++i)
        pinMode(cols[i], INPUT);
    for (int i = 0; i < 4; ++i)
        pinMode(rows[i], OUTPUT);
    pinMode(redLed, OUTPUT);
    pinMode(greenLed, OUTPUT);
    lastToggle = millis();
    Serial.begin(9600);
    /* digitalWrite(redLed, HIGH); */
    /* digitalWrite(greenLed, HIGH); */
}

void activateRow(int r) {
    for (int i = 0; i < 4; ++i)
        digitalWrite(rows[i], i == r);
}

void printChar(char c) {
    char key[2];
    key[0] = c;
    key[1] = '\0';
    Serial.print(key);
}

char getRawKey() {
    char key = 0;
    for (int r = 0; r < 4; ++r) {
        activateRow(r);
        for (int c = 0; c < 3; ++c) {
            int v = digitalRead(cols[c]);
            if (v) {
                key = rowColsToChar[r][c];
            }
        }
    }
    return key;
}

char debounceKey(char key) {
    char newStableKey = 0;
    if (key == lastKey) {
        unsigned long stableForMillis = millis() - lastToggle;
        if (stableForMillis > DEBOUNCE_TIME) {
            if (key != lastStableKey) {
                newStableKey = key;
            }
            lastStableKey = key;
        }
    }
    if (key != lastKey) {
        lastToggle = millis();
    }
    lastKey = key;
    return newStableKey;
}

char getKey() {
    char key = getRawKey();
    char debouncedKey = debounceKey(key);
}

void loop() {
    const char key = getKey();
    if (key) {
        printChar(key);
        if (key == password[correctKeys]) {
            correctKeys++;
            if (password[correctKeys] == '\0') {
                Serial.print("Correct keys ");
                Serial.println(correctKeys);
                correctKeys = 0;
                digitalWrite(redLed, LOW);
                digitalWrite(greenLed, HIGH);
                delay(2000);
                digitalWrite(greenLed, LOW);
            }
            else {
                digitalWrite(redLed, HIGH);
            }
        }
        else {
            correctKeys = 0;
            digitalWrite(redLed, HIGH);
        }
    }
}
