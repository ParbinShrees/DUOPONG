/*
  DUOPONG HARDWARE TEST

  This is a separate diagnostic sketch.
  Use it to test LCD, MCP23017, LEDs, buttons,
  servos, buzzer and ultrasonic sensors.

  Do NOT upload this together with DUOPONG_ESP32.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <Adafruit_MCP23X17.h>

LiquidCrystal_I2C lcd(0x27,16,2);
Adafruit_MCP23X17 mcp;

#define SERVO1 4
#define SERVO2 14
#define BUZZER 22
#define TRIG1 2
#define ECHO1 15
#define TRIG2 12
#define ECHO2 21

Servo servo1, servo2;

void setup(){
  Serial.begin(115200);
  Wire.begin();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("DUOPONG TEST");

  if(!mcp.begin_I2C(0x20)){
    Serial.println("MCP23017 ERROR");
    while(true) delay(100);
  }

  for(int i=0;i<6;i++)mcp.pinMode(i,OUTPUT);
  mcp.pinMode(6,INPUT_PULLUP);
  mcp.pinMode(7,INPUT_PULLUP);

  pinMode(TRIG1,OUTPUT); pinMode(ECHO1,INPUT);
  pinMode(TRIG2,OUTPUT); pinMode(ECHO2,INPUT);
  pinMode(BUZZER,OUTPUT);

  servo1.attach(SERVO1);
  servo2.attach(SERVO2);
  servo1.write(90);
  servo2.write(90);

  Serial.println("DUOPONG HARDWARE TEST READY");
}

void loop(){
  for(int i=0;i<6;i++){
    mcp.digitalWrite(i,HIGH);
    delay(100);
    mcp.digitalWrite(i,LOW);
  }

  if(mcp.digitalRead(6)==LOW){
    Serial.println("BUTTON 1 PRESSED");
    servo1.write(35); tone(BUZZER,1000,100);
    delay(200); servo1.write(90);
  }

  if(mcp.digitalRead(7)==LOW){
    Serial.println("BUTTON 2 PRESSED");
    servo2.write(35); tone(BUZZER,1200,100);
    delay(200); servo2.write(90);
  }

  long d1=getDistance(TRIG1,ECHO1);
  long d2=getDistance(TRIG2,ECHO2);

  Serial.print("Sensor 1: ");
  Serial.print(d1);
  Serial.print(" cm | Sensor 2: ");
  Serial.print(d2);
  Serial.println(" cm");

  delay(500);
}

long getDistance(int trig,int echo){
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);

  long duration=pulseIn(echo,HIGH,25000);
  if(duration==0)return 999;
  return duration*0.034/2;
}
