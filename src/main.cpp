#include <Arduino.h>
void setup() {
 Serial.begin(9600);
 int LEFT = 3;
 int CENTER = 5;
 int RIGHT = 6;
 int TOP = 9;
 int buzzer1 = 10;
 int buzzer2 = 11;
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
void loop() {

}