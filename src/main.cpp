#include <Arduino.h>
void setup() {
 for (int i = 0; i < 13; i++) {
  pinMode(i, OUTPUT);
 }
 Serial.begin(9600);
}

void loop() {
 for (int i = 0; i < 13; i++) {
  digitalWrite(i-1, LOW);
  digitalWrite(i, HIGH);
  Serial.println(i);
  delay(1000);
 }
}