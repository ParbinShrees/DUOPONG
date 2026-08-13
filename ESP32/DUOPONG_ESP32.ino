/*
  DUOPONG - ESP32 ROBOT PONG GAME
  Main controller for the complete project.

  Hardware assumed:
  - ESP32 DevKit V1
  - 2 x L298N motor drivers
  - 4 x DC motors
  - 2 x servos
  - 2 x analog joysticks
  - 2 x HC-SR04 ultrasonic sensors
  - 6 x LEDs
  - 2 x push buttons
  - 16x2 I2C LCD (0x27)
  - MCP23017 I/O expander (0x20)
  - buzzer

  IMPORTANT:
  Verify GPIOs against your exact ESP32 board before wiring.
  HC-SR04 ECHO must be reduced to 3.3V before entering ESP32.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <Adafruit_MCP23X17.h>

const char* WIFI_SSID = "DUOPONG";
const char* WIFI_PASSWORD = "12345678";

WebServer server(80);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Adafruit_MCP23X17 mcp;

// Robot 1 motor driver
#define R1_IN1 16
#define R1_IN2 17
#define R1_IN3 18
#define R1_IN4 19
#define R1_ENA 5
#define R1_ENB 23

// Robot 2 motor driver
#define R2_IN1 25
#define R2_IN2 26
#define R2_IN3 27
#define R2_IN4 32
#define R2_ENA 33
#define R2_ENB 13

// Servos
#define SERVO_R1 4
#define SERVO_R2 14

Servo servoR1;
Servo servoR2;

// Joysticks
#define JOY1_X 34
#define JOY1_Y 35
#define JOY2_X 36
#define JOY2_Y 39

// Ultrasonic
#define TRIG_R1 2
#define ECHO_R1 15
#define TRIG_R2 12
#define ECHO_R2 21

// Buzzer
#define BUZZER 22

// MCP23017
#define LED_R1_1 0
#define LED_R1_2 1
#define LED_R1_3 2
#define LED_R2_1 3
#define LED_R2_2 4
#define LED_R2_3 5
#define BUTTON_R1 6
#define BUTTON_R2 7

int scoreR1 = 0;
int scoreR2 = 0;
const int WINNING_SCORE = 5;

bool gameRunning = true;
bool ballDetectedR1 = false;
bool ballDetectedR2 = false;

const int SERVO_REST = 90;
const int SERVO_HIT = 35;
const int JOYSTICK_CENTER = 2048;
const int JOYSTICK_DEADZONE = 500;

unsigned long lastSensorCheck = 0;

const char MAIN_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>DUOPONG ADMIN</title>
<style>
body{margin:0;font-family:Arial,sans-serif;background:#111;color:#fff;text-align:center}
.header{background:#1c1c1c;padding:20px;border-bottom:2px solid #333}
.header h1{margin:0;font-size:32px}.header p{color:#aaa}
.scoreboard{display:flex;justify-content:center;gap:20px;margin:30px 10px}
.player{width:40%;max-width:300px;padding:25px;border-radius:15px;background:#202020}
.score{font-size:80px;font-weight:bold;margin:10px}
button{border:0;border-radius:10px;padding:15px 25px;margin:6px;font-size:18px;cursor:pointer}
.plus{background:#2ecc71;color:#fff}.minus{background:#e74c3c;color:#fff}
.flap{background:#3498db;color:#fff}.reset{background:#f39c12;color:#fff}
.stop{background:#c0392b;color:#fff}.status{margin:25px;padding:15px;background:#202020;border-radius:10px}
@media(max-width:600px){.scoreboard{flex-direction:column;align-items:center}.player{width:80%}}
</style>
</head>
<body>
<div class="header"><h1>DUOPONG</h1><p>ESP32 Robot Pong Admin Panel</p></div>
<div class="scoreboard">
<div class="player"><h2>ROBOT 1</h2><div class="score" id="score1">0</div>
<button class="plus" onclick="addPoint(1)">+1</button>
<button class="minus" onclick="minusPoint(1)">-1</button><br>
<button class="flap" onclick="flap(1)">FLAP</button></div>
<div class="player"><h2>ROBOT 2</h2><div class="score" id="score2">0</div>
<button class="plus" onclick="addPoint(2)">+1</button>
<button class="minus" onclick="minusPoint(2)">-1</button><br>
<button class="flap" onclick="flap(2)">FLAP</button></div>
</div>
<button class="reset" onclick="resetGame()">RESET GAME</button>
<button class="stop" onclick="stopGame()">STOP ROBOTS</button>
<div class="status">Status: <strong id="status">RUNNING</strong></div>
<script>
function addPoint(p){fetch("/add?player="+p)}
function minusPoint(p){fetch("/minus?player="+p)}
function flap(p){fetch("/flap?player="+p)}
function resetGame(){fetch("/reset")}
function stopGame(){fetch("/stop")}
function updateScore(){
 fetch("/score").then(r=>r.json()).then(d=>{
 document.getElementById("score1").innerText=d.r1;
 document.getElementById("score2").innerText=d.r2;
 document.getElementById("status").innerText=d.running?"RUNNING":"GAME OVER";
 });
}
setInterval(updateScore,500); updateScore();
</script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  delay(500);

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("DUOPONG");
  lcd.setCursor(0,1);
  lcd.print("Starting...");

  if (!mcp.begin_I2C(0x20)) {
    Serial.println("MCP23017 NOT FOUND");
    lcd.clear();
    lcd.print("MCP ERROR");
    while(true) delay(100);
  }

  for(int i=0;i<6;i++) mcp.pinMode(i, OUTPUT);
  mcp.pinMode(BUTTON_R1, INPUT_PULLUP);
  mcp.pinMode(BUTTON_R2, INPUT_PULLUP);

  pinMode(R1_IN1,OUTPUT); pinMode(R1_IN2,OUTPUT);
  pinMode(R1_IN3,OUTPUT); pinMode(R1_IN4,OUTPUT);
  pinMode(R2_IN1,OUTPUT); pinMode(R2_IN2,OUTPUT);
  pinMode(R2_IN3,OUTPUT); pinMode(R2_IN4,OUTPUT);

  ledcAttach(R1_ENA,1000,8);
  ledcAttach(R1_ENB,1000,8);
  ledcAttach(R2_ENA,1000,8);
  ledcAttach(R2_ENB,1000,8);

  pinMode(TRIG_R1,OUTPUT); pinMode(ECHO_R1,INPUT);
  pinMode(TRIG_R2,OUTPUT); pinMode(ECHO_R2,INPUT);
  pinMode(BUZZER,OUTPUT);

  servoR1.attach(SERVO_R1);
  servoR2.attach(SERVO_R2);
  servoR1.write(SERVO_REST);
  servoR2.write(SERVO_REST);

  stopRobot1();
  stopRobot2();
  ledTest();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_SSID,WIFI_PASSWORD);
  IPAddress ip=WiFi.softAPIP();

  Serial.println("\n==============================");
  Serial.println("DUOPONG READY");
  Serial.print("WiFi: "); Serial.println(WIFI_SSID);
  Serial.print("Password: "); Serial.println(WIFI_PASSWORD);
  Serial.print("Admin: http://"); Serial.println(ip);
  Serial.println("==============================");

  lcd.clear();
  lcd.setCursor(0,0); lcd.print("DUOPONG READY");
  lcd.setCursor(0,1); lcd.print(ip);

  server.on("/",handleHome);
  server.on("/score",handleScore);
  server.on("/add",handleAdd);
  server.on("/minus",handleMinus);
  server.on("/reset",handleReset);
  server.on("/flap",handleFlap);
  server.on("/stop",handleStop);
  server.begin();

  delay(1500);
  updateLCD();
}

void loop() {
  server.handleClient();

  if(gameRunning){
    controlRobot1();
    controlRobot2();
  }

  checkButtons();

  if(millis()-lastSensorCheck>100){
    lastSensorCheck=millis();
    checkBallDetection();
  }

  serialAdmin();
  delay(10);
}

void controlRobot1(){
  int y=analogRead(JOY1_Y);
  int d=y-JOYSTICK_CENTER;
  if(abs(d)<JOYSTICK_DEADZONE){stopRobot1();return;}
  int speed=constrain(map(abs(d),JOYSTICK_DEADZONE,2048,80,255),80,255);
  if(d>0) robot1Forward(speed); else robot1Backward(speed);
}

void controlRobot2(){
  int y=analogRead(JOY2_Y);
  int d=y-JOYSTICK_CENTER;
  if(abs(d)<JOYSTICK_DEADZONE){stopRobot2();return;}
  int speed=constrain(map(abs(d),JOYSTICK_DEADZONE,2048,80,255),80,255);
  if(d>0) robot2Forward(speed); else robot2Backward(speed);
}

void robot1Forward(int speed){
  digitalWrite(R1_IN1,HIGH); digitalWrite(R1_IN2,LOW);
  digitalWrite(R1_IN3,HIGH); digitalWrite(R1_IN4,LOW);
  ledcWrite(R1_ENA,speed); ledcWrite(R1_ENB,speed);
}

void robot1Backward(int speed){
  digitalWrite(R1_IN1,LOW); digitalWrite(R1_IN2,HIGH);
  digitalWrite(R1_IN3,LOW); digitalWrite(R1_IN4,HIGH);
  ledcWrite(R1_ENA,speed); ledcWrite(R1_ENB,speed);
}

void stopRobot1(){
  digitalWrite(R1_IN1,LOW); digitalWrite(R1_IN2,LOW);
  digitalWrite(R1_IN3,LOW); digitalWrite(R1_IN4,LOW);
  ledcWrite(R1_ENA,0); ledcWrite(R1_ENB,0);
}

void robot2Forward(int speed){
  digitalWrite(R2_IN1,HIGH); digitalWrite(R2_IN2,LOW);
  digitalWrite(R2_IN3,HIGH); digitalWrite(R2_IN4,LOW);
  ledcWrite(R2_ENA,speed); ledcWrite(R2_ENB,speed);
}

void robot2Backward(int speed){
  digitalWrite(R2_IN1,LOW); digitalWrite(R2_IN2,HIGH);
  digitalWrite(R2_IN3,LOW); digitalWrite(R2_IN4,HIGH);
  ledcWrite(R2_ENA,speed); ledcWrite(R2_ENB,speed);
}

void stopRobot2(){
  digitalWrite(R2_IN1,LOW); digitalWrite(R2_IN2,LOW);
  digitalWrite(R2_IN3,LOW); digitalWrite(R2_IN4,LOW);
  ledcWrite(R2_ENA,0); ledcWrite(R2_ENB,0);
}

void flapRobot1(){
  servoR1.write(SERVO_HIT); beep(1000); delay(180); servoR1.write(SERVO_REST);
}

void flapRobot2(){
  servoR2.write(SERVO_HIT); beep(1200); delay(180); servoR2.write(SERVO_REST);
}

void checkButtons(){
  if(mcp.digitalRead(BUTTON_R1)==LOW){flapRobot1();delay(300);}
  if(mcp.digitalRead(BUTTON_R2)==LOW){flapRobot2();delay(300);}
}

long distanceCM(int trig,int echo){
  digitalWrite(trig,LOW); delayMicroseconds(2);
  digitalWrite(trig,HIGH); delayMicroseconds(10);
  digitalWrite(trig,LOW);
  long duration=pulseIn(echo,HIGH,25000);
  if(duration==0) return 999;
  return duration*0.034/2;
}

void checkBallDetection(){
  long d1=distanceCM(TRIG_R1,ECHO_R1);
  delay(3);
  long d2=distanceCM(TRIG_R2,ECHO_R2);

  if(d1<=12 && !ballDetectedR1){ballDetectedR1=true;addScore(2);}
  if(d2<=12 && !ballDetectedR2){ballDetectedR2=true;addScore(1);}
  if(d1>20) ballDetectedR1=false;
  if(d2>20) ballDetectedR2=false;
}

void addScore(int player){
  if(!gameRunning)return;
  if(player==1)scoreR1++;
  if(player==2)scoreR2++;
  updateLEDs(); updateLCD(); beep(1500);

  if(scoreR1>=WINNING_SCORE)gameOver(1);
  if(scoreR2>=WINNING_SCORE)gameOver(2);
}

void minusScore(int player){
  if(player==1 && scoreR1>0)scoreR1--;
  if(player==2 && scoreR2>0)scoreR2--;
  updateLEDs(); updateLCD();
}

void resetGame(){
  scoreR1=0; scoreR2=0; gameRunning=true;
  ballDetectedR1=false; ballDetectedR2=false;
  servoR1.write(SERVO_REST); servoR2.write(SERVO_REST);
  stopRobot1(); stopRobot2(); updateLEDs(); updateLCD();
  Serial.println("GAME RESET");
}

void gameOver(int winner){
  gameRunning=false;
  stopRobot1(); stopRobot2();
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("WINNER: ROBOT "); lcd.print(winner);
  lcd.setCursor(0,1); lcd.print(scoreR1); lcd.print(" - "); lcd.print(scoreR2);

  for(int i=0;i<5;i++){
    if(winner==1)allR1LEDs(true); else allR2LEDs(true);
    beep(1800); delay(150); allLEDsOff(); delay(150);
  }
}

void updateLCD(){
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("DUOPONG SCORE");
  lcd.setCursor(0,1); lcd.print("R1:"); lcd.print(scoreR1);
  lcd.print("    R2:"); lcd.print(scoreR2);
}

void updateLEDs(){
  mcp.digitalWrite(LED_R1_1,scoreR1>=1);
  mcp.digitalWrite(LED_R1_2,scoreR1>=2);
  mcp.digitalWrite(LED_R1_3,scoreR1>=3);
  mcp.digitalWrite(LED_R2_1,scoreR2>=1);
  mcp.digitalWrite(LED_R2_2,scoreR2>=2);
  mcp.digitalWrite(LED_R2_3,scoreR2>=3);
}

void allLEDsOff(){for(int i=0;i<6;i++)mcp.digitalWrite(i,LOW);}

void allR1LEDs(bool state){
  mcp.digitalWrite(LED_R1_1,state);
  mcp.digitalWrite(LED_R1_2,state);
  mcp.digitalWrite(LED_R1_3,state);
}

void allR2LEDs(bool state){
  mcp.digitalWrite(LED_R2_1,state);
  mcp.digitalWrite(LED_R2_2,state);
  mcp.digitalWrite(LED_R2_3,state);
}

void ledTest(){
  allLEDsOff();
  for(int i=0;i<6;i++){mcp.digitalWrite(i,HIGH);delay(100);mcp.digitalWrite(i,LOW);}
}

void beep(int frequency){tone(BUZZER,frequency,100);}

void handleHome(){server.send_P(200,"text/html",MAIN_PAGE);}

void handleScore(){
  String json="{\"r1\":"+String(scoreR1)+",\"r2\":"+String(scoreR2)+",\"running\":"+(gameRunning?String("true"):String("false"))+"}";
  server.send(200,"application/json",json);
}

void handleAdd(){
  if(server.hasArg("player"))addScore(server.arg("player").toInt());
  server.send(200,"text/plain","OK");
}

void handleMinus(){
  if(server.hasArg("player"))minusScore(server.arg("player").toInt());
  server.send(200,"text/plain","OK");
}

void handleReset(){resetGame();server.send(200,"text/plain","RESET");}

void handleFlap(){
  if(server.hasArg("player")){
    int p=server.arg("player").toInt();
    if(p==1)flapRobot1();
    if(p==2)flapRobot2();
  }
  server.send(200,"text/plain","FLAP");
}

void handleStop(){
  stopRobot1(); stopRobot2(); gameRunning=false;
  server.send(200,"text/plain","STOPPED");
}

void serialAdmin(){
  if(!Serial.available())return;
  String command=Serial.readStringUntil('\n');
  command.trim(); command.toUpperCase();

  if(command=="+1")addScore(1);
  else if(command=="-1")minusScore(1);
  else if(command=="+2")addScore(2);
  else if(command=="-2")minusScore(2);
  else if(command=="RESET")resetGame();
  else if(command=="F1")flapRobot1();
  else if(command=="F2")flapRobot2();
  else if(command=="STOP"){stopRobot1();stopRobot2();gameRunning=false;}
  else if(command=="SCORE"){
    Serial.print("ROBOT 1: ");Serial.println(scoreR1);
    Serial.print("ROBOT 2: ");Serial.println(scoreR2);
  }
}
