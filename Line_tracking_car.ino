int sensorPins[6] = {A0, A1, A2, A3, A4, A5};

void setup() {
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i < 6; i++) {
    Serial.print(analogRead(sensorPins[i]));
    Serial.print("  ");
  }
  Serial.println();
  delay(300);
}