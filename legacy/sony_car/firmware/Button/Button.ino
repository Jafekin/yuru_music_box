int val0 = 0, val1 = 0;

void setup() {
    Serial.begin(115200);
}

void loop() {
    val0 = analogRead(0);
    val1 = analogRead(1);

    Serial.printf("Analog0:%d\tAnalog1:%d\n", val0, val1);
    delay(100);
}