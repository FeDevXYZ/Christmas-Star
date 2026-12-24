#include <Arduino.h>
#include <musica.h>
#include <WiFiS3.h>
const char* ssid = "TIM-66963976";
const char* password = "6R9dR3PbyDskdhX7H42SPS3N";
WiFiServer server(80);
int selectedAnimation = 1;
int playingAnimation = 1;
bool riproduciMusica = false;
void checkHTTP() {
 WiFiClient client = server.available();
 if (!client) return;
 client.setTimeout(100);
 String request = client.readStringUntil('\n');
 request.trim();
 if (request.indexOf("GET /anim/1") >= 0) {
  selectedAnimation = 1;
 }
 if (request.indexOf("GET /anim/2") >= 0) {
  selectedAnimation = 2;
 }
 if (request.indexOf("GET /anim/3") >= 0) {
  selectedAnimation = 3;
 }
 if (request.indexOf("GET /anim/4") >= 0) {
  selectedAnimation = 4;
 }
 if (request.indexOf("GET /anim/5") >= 0) {
  selectedAnimation = 5;
 }
 if (request.indexOf("GET /anim/5") >= 0) {
  selectedAnimation = 5;
 }
 if (request.indexOf("GET /anim/6") >= 0) {
  selectedAnimation = 6;
 }
 if (request.indexOf("GET /anim/7") >= 0) {
  selectedAnimation = 7;
 }
 if (request.indexOf("GET /musica HTTP") >= 0) {
  riproduciMusica = !riproduciMusica;
 }
 if (request.indexOf("GET /musica/0") >= 0) {
  selectMusic(0);
 }
 if (request.indexOf("GET /musica/1") >= 0) {
  selectMusic(1);
 }
 if (request.indexOf("GET /musica/2") >= 0) {
  selectMusic(2);
 }
 if (request.indexOf("GET /musica/3") >= 0) {
  selectMusic(3);
 }
 if (request.indexOf("GET /musica/4") >= 0) {
  selectMusic(4);
 }
 if (request.indexOf("GET /musica/5") >= 0) {
  selectMusic(5);
 }
 if (request.indexOf("GET /musica/6") >= 0) {
  selectMusic(6);
 }
 client.print(R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>Christmas Star</title>
</head>
<body>
<h1 style="z-index: 10">Christmas Star</h1>
<div class="section">
<p> Light controls</p>
<button onclick="location.href='/anim/3'">Blink (dal basso verso l'alto)</button>
<button onclick="location.href='/anim/1'">Blink (dall'alto verso il basso)</button>
<button onclick="location.href='/anim/5'">Fade (da sinistra verso destra) </button>
<button onclick="location.href='/anim/6'">Fade (da destra verso sinistra)</button>
<button onclick="location.href='/anim/4'">Fade (dal basso verso l'alto)</button>
<button onclick="location.href='/anim/2'">Fade (dall'alto verso il basso)</button>
<button onclick="location.href='/anim/7'">Random</button>
</div>
<p> </p>
<div class="section"><p>Music controls</p>
<button onclick="location.href='/musica'">Toggle musica</button>
<p> </p>
<button onclick="location.href='/musica/0'">Carol of the bells</button>
<button onclick="location.href='/musica/1'">Jingle Bells</button>
<button onclick="location.href='/musica/2'">We wish you a merry Christmas</button>
<button onclick="location.href='/musica/3'">Deck the halls</button>
<button onclick="location.href='/musica/4'">Astro del ciel</button>
<button onclick="location.href='/musica/5'">Joy to the world</button>
<button onclick="location.href='/musica/6'">Adeste fideles</button>
<button onclick="location.href='/musica/7'">Gloria</button>
<button onclick="location.href='/musica/8'">Tu scendi dalle stelle</button>
<button onclick="location.href='/musica/9'">Random music</button>
</div>
</body>
<style>
  button{
    border-radius: 10px;
    margin: 5px;
    color: black;
    background: white;
    border: solid 1px black;
    padding: 2px 8px 2px 8px;
  }
  .section{
   border-radius: 10px;
   margin: 24px 4px 24px 8px;
   padding: 16px 8px 16px 8px;
   background: #faf9e3;
  }
</style>
</html>
)rawliteral");
 if (request.indexOf("GET /musica/7") >= 0) {
  selectMusic(7);
 }
 if (request.indexOf("GET /musica/8") >= 0) {
  selectMusic(8);
 }
 if (request.indexOf("GET /musica/9") >= 0) {
  selectMusic(9);
 }


 client.stop();
}
bool override = false;
bool shouldStopAnimation() {
 checkHTTP();
 if (!override){
  if (playingAnimation != selectedAnimation) {
   return true;
  }
  return false;
 }
 return false;
}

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
 int status = WiFi.begin(ssid, password);
 while (status != WL_CONNECTED) {
  analogWrite(TOP, 255);
 }
 analogWrite(RIGHT, 255);
 server.begin();
 Serial.println(WiFi.localIP());
 while (WiFi.localIP() == IPAddress(0,0,0,0)) {
  Serial.println("Nothing yet...");
  delay(500);
 }
 Serial.print("Seems like it connected. IP: ");
 Serial.println(WiFi.localIP());
 startMusic();
}

int calculatePWM(int value = 0) {
 int calculated = 255 * pow((float)value / 255.0, 2.2);
 return calculated;
}
// From left to right
void fade1(){
 for (int i = 50; i < 455; i++){
  if (shouldStopAnimation()) {return;}
  analogWrite(LEFT, constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, constrain(calculatePWM(i)-50, 0, 255));
  analogWrite(RIGHT, constrain(calculatePWM(i)-200, 0, 200));
  delay(50);
 }
 for (int i = 50; i < 455; i++){
  if (shouldStopAnimation()) {return;}
  analogWrite(LEFT, 200-constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, 255-constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, 255-constrain(calculatePWM(i)-50, 0, 255));
  analogWrite(RIGHT, 200-constrain(calculatePWM(i)-200, 0, 200));
  delay(50);
 }
}
// From bottom to top
void fade2(){
 for (int i = 50; i < 455; i++){
  if (shouldStopAnimation()) {return;}
  analogWrite(LEFT, constrain(calculatePWM(i), 0, 200));
  analogWrite(RIGHT, constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, constrain(calculatePWM(i)-200, 0, 255));
  delay(50);
 }
 for (int i = 50; i < 455; i++){
  if (shouldStopAnimation()) {return;}
  analogWrite(LEFT, 200-constrain(calculatePWM(i), 0, 200));
  analogWrite(RIGHT, 200-constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, 255-constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, 255-constrain(calculatePWM(i)-200, 0, 255));
  delay(50);
 }
}
// From right to left
void fade3(){
 for (int i = 50; i < 455; i++){
  if (shouldStopAnimation()) {return;}
  analogWrite(RIGHT, constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, constrain(calculatePWM(i)-50, 0, 255));
  analogWrite(LEFT, constrain(calculatePWM(i)-200, 0, 200));
  delay(50);
 }
 for (int i = 50; i < 455; i++){
  if (shouldStopAnimation()) {return;}
  analogWrite(RIGHT, 200-constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, 255-constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, 255-constrain(calculatePWM(i)-50, 0, 255));
  analogWrite(LEFT, 200-constrain(calculatePWM(i)-200, 0, 200));
  delay(50);
 }
}
// From top to bottom
void fade4(){
 for (int i = 50; i < 455; i++){
  if (shouldStopAnimation()) {return;}
  analogWrite(LEFT, constrain(calculatePWM(i)-150, 0, 200));
  analogWrite(RIGHT, constrain(calculatePWM(i)-150, 0, 200));
  analogWrite(CENTER, constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, constrain(calculatePWM(i), 0, 255));
  delay(50);
 }
 for (int i = 50; i < 455; i++){
  if (shouldStopAnimation()) {return;}
  analogWrite(LEFT, 200-constrain(calculatePWM(i), 0, 200));
  analogWrite(RIGHT, 200-constrain(calculatePWM(i), 0, 200));
  analogWrite(CENTER, 255-constrain(calculatePWM(i)-100, 0, 255));
  analogWrite(TOP, 255-constrain(calculatePWM(i)-200, 0, 255));
  delay(50);
 }
}
// Fast blink | left - center/top - right |
void blink1() {
 for (int i = 0; i < 5; i++) {
  if (shouldStopAnimation()) {return;}
  analogWrite(LEFT, 0);
  analogWrite(RIGHT, 0);
  analogWrite(CENTER, 0);
  analogWrite(TOP, 0);
  delay(500);
  analogWrite(LEFT, 255);
  analogWrite(RIGHT, 255);
  delay(250);
  analogWrite(CENTER, 255);
  delay(250);
  analogWrite(TOP, 255);
  delay(250);
  for (int i = 0; i < 4; i++) {
   analogWrite(LEFT, 0);
   analogWrite(RIGHT, 0);
   analogWrite(CENTER, 0);
   analogWrite(TOP, 0);
   delay(100);
   analogWrite(LEFT, 255);
   analogWrite(RIGHT, 255);
   analogWrite(CENTER, 255);
   analogWrite(TOP, 255);
   delay(100);
  }
 }
}
// Fast blink | left - center/top - right |
void blink2() {
 for (int i = 0; i < 5; i++) {
  if (shouldStopAnimation()) {return;}
  analogWrite(LEFT, 0);
  analogWrite(RIGHT, 0);
  analogWrite(CENTER, 0);
  analogWrite(TOP, 0);
  delay(500);
  analogWrite(TOP, 255);
  delay(250);
  analogWrite(CENTER, 255);
  delay(250);
  analogWrite(LEFT, 255);
  analogWrite(RIGHT, 255);
  delay(250);
  for (int i = 0; i < 4; i++) {
   analogWrite(LEFT, 0);
   analogWrite(RIGHT, 0);
   analogWrite(CENTER, 0);
   analogWrite(TOP, 0);
   delay(100);
   analogWrite(LEFT, 255);
   analogWrite(RIGHT, 255);
   analogWrite(CENTER, 255);
   analogWrite(TOP, 255);
   delay(100);
  }
 }
}
void randomAnim() {
 int a = random(1, 7);
 switch (a) {
  case 1: blink2(); break;
  case 2: fade4(); break;
  case 3: blink1(); break;
  case 4: fade2(); break;
  case 5: fade1(); break;
  case 6: fade3(); break;
 }
}
void loop() {
 playingAnimation = selectedAnimation;
 switch (playingAnimation) {
  case 1: blink2(); override=false; break;
   case 2: fade4(); override=false; break;
   case 3: blink1(); override=false; break;
   case 4: fade2(); override=false; break;
  case 5: fade1(); override=false; break;
  case 6: fade3(); override=false; break;
  case 7: randomAnim(); override=true; break;
 }
}