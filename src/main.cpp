#include <Arduino.h>
int LEFT = 3;
int CENTER = 5;
int RIGHT = 6;
int TOP = 9;
int buzzer1 = 10;
int buzzer2 = 11;
void setup() {
 Serial.begin(9600);
 pinMode(LEFT, OUTPUT);
 pinMode(CENTER, OUTPUT);
 pinMode(RIGHT, OUTPUT);
 pinMode(LEFT, OUTPUT);
 pinMode(TOP, OUTPUT);
 pinMode(buzzer1, OUTPUT);
 pinMode(buzzer2, OUTPUT);
}

int calculatePWM(int value = 0) {
 int calculated = 255 * pow((float)value / 255.0, 2.2);
 return calculated;
}
// From left to right
void fade1(){
 for (int i = 50; i < 455; i++){
  analogWrite(LEFT, constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, constrain(calculatePWM(i)-50, 0, 255));
  analogWrite(RIGHT, constrain(calculatePWM(i)-200, 0, 200));
  delay(50);
 }
 for (int i = 50; i < 455; i++){
  analogWrite(LEFT, 255-constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, 255-constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, 255-constrain(calculatePWM(i)-50, 0, 255));
  analogWrite(RIGHT, 255-constrain(calculatePWM(i)-200, 0, 200));
  delay(50);
 }
}
// From bottom to top
void fade2(){
 for (int i = 50; i < 455; i++){
  analogWrite(LEFT, constrain(calculatePWM(i), 0, 200));
  analogWrite(RIGHT, constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, constrain(calculatePWM(i)-200, 0, 255));
  delay(50);
 }
 for (int i = 50; i < 455; i++){
  analogWrite(LEFT, 255-constrain(calculatePWM(i), 0, 200));
  analogWrite(RIGHT, 255-constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, 255-constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, 255-constrain(calculatePWM(i)-200, 0, 255));
  delay(50);
 }
}
// From right to left
void fade3(){
 for (int i = 50; i < 455; i++){
  analogWrite(RIGHT, constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, constrain(calculatePWM(i)-50, 0, 255));
  analogWrite(LEFT, constrain(calculatePWM(i)-200, 0, 200));
  delay(50);
 }
 for (int i = 50; i < 455; i++){
  analogWrite(RIGHT, 255-constrain(calculatePWM(i), 0, 255)-60);
  analogWrite(CENTER, 255-constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, 255-constrain(calculatePWM(i)-50, 0, 255));
  analogWrite(LEFT, 255-constrain(calculatePWM(i)-200, 0, 255)-60);
  delay(50);
 }
}
// From top to bottom
void fade4(){
 for (int i = 50; i < 455; i++){
  analogWrite(LEFT, constrain(calculatePWM(i)-150, 0, 200));
  analogWrite(RIGHT, constrain(calculatePWM(i)-150, 0, 200));
  analogWrite(CENTER, constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, constrain(calculatePWM(i), 0, 255));
  delay(50);
 }
 for (int i = 50; i < 455; i++){
  analogWrite(LEFT, 255-constrain(calculatePWM(i), 0, 200));
  analogWrite(RIGHT, 255-constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, 255-constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, 255-constrain(calculatePWM(i)-200, 0, 255));
  delay(50);
 }
}
// Fast blink | left - center/top - right |
void blink1() {
 for (int i = 0; i < 5; i++) {
  digitalWrite(LEFT, LOW);
  digitalWrite(RIGHT, LOW);
  digitalWrite(CENTER, LOW);
  digitalWrite(TOP, LOW);
  delay(500);
  digitalWrite(LEFT, HIGH);
  digitalWrite(RIGHT, HIGH);
  delay(250);
  digitalWrite(CENTER, HIGH);
  delay(250);
  digitalWrite(TOP, HIGH);
  delay(250);
  for (int i = 0; i < 4; i++) {
   digitalWrite(LEFT, LOW);
   digitalWrite(RIGHT, LOW);
   digitalWrite(CENTER, LOW);
   digitalWrite(TOP, LOW);
   delay(100);
   digitalWrite(LEFT, HIGH);
   digitalWrite(RIGHT, HIGH);
   digitalWrite(CENTER, HIGH);
   digitalWrite(TOP, HIGH);
   delay(100);
  }
 }
}
// Fast blink | left - center/top - right |
void blink2() {
 for (int i = 0; i < 5; i++) {
  digitalWrite(LEFT, LOW);
  digitalWrite(RIGHT, LOW);
  digitalWrite(CENTER, LOW);
  digitalWrite(TOP, LOW);
  delay(500);
  digitalWrite(TOP, HIGH);
  delay(250);
  digitalWrite(CENTER, HIGH);
  delay(250);
  digitalWrite(LEFT, HIGH);
  digitalWrite(RIGHT, HIGH);
  delay(250);
  for (int i = 0; i < 4; i++) {
   digitalWrite(LEFT, LOW);
   digitalWrite(RIGHT, LOW);
   digitalWrite(CENTER, LOW);
   digitalWrite(TOP, LOW);
   delay(100);
   digitalWrite(LEFT, HIGH);
   digitalWrite(RIGHT, HIGH);
   digitalWrite(CENTER, HIGH);
   digitalWrite(TOP, HIGH);
   delay(100);
  }
 }
}
void loop() {
 blink2();
 fade4();
 fade2();
 blink1();
 fade1();
 fade3();
}