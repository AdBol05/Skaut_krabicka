#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

String code = "01887";

#define time 600000
#define i0 10
#define i1 11
#define i2 12
#define i3 13
#define i4 14
#define i5 15
#define i6 16
#define i7 17
#define i8 18
#define i9 19

long int end = -1;
bool active = false;
int prev_sec = -1;
//String status = "";
String input = "";

LiquidCrystal_I2C lcd(0x27,  16, 2);

void start(){
  if(!active){
    lcd.clear();
    active = true;
    end = millis() + time;
    //status = "AKTIVNI"
  }
}

void update(){
  lcd.setCursor(5, 1);
  lcd.print("-----");
  lcd.setCursor(5, 1);
  lcd.print(input);
  digitalWrite(LED_BUILTIN, LOW);
  delay(250);
}

void setup() {
  //delay(3000);
  Wire.setSDA(4);
  Wire.setSCL(5);
  Wire.begin();

  pinMode(22, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);

  pinMode(i0, INPUT_PULLUP);
  pinMode(i1, INPUT_PULLUP);
  pinMode(i2, INPUT_PULLUP);
  pinMode(i3, INPUT_PULLUP);
  pinMode(i4, INPUT_PULLUP);
  pinMode(i5, INPUT_PULLUP);
  pinMode(i6, INPUT_PULLUP);
  pinMode(i7, INPUT_PULLUP);
  pinMode(i8, INPUT_PULLUP);
  pinMode(i9, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(22), start, RISING);
  lcd.init();
  lcd.backlight();
  digitalWrite(LED_BUILTIN, HIGH);
  //lcd.setCursor(0, 0);
  //lcd.print("startup");
  /*Serial.begin(9600);
  Serial.print("Time: ");
  Serial.println(time);*/
  //delay(3000);

  /*Serial.begin(9600);
  Serial.println("Init...");

  Serial.println("Detected I2C devices:");

  byte address, error;

  for(address = 0x01; address <= 0xFE; address++){
    Wire.beginTransmission(address);
    error = Wire.endTransmission();
    if (error == 0){Serial.print(" - Ox"); Serial.println(address, HEX);}
  }*/
}

void loop() {
  if(active && end > millis()){
    long int diff = end - millis();
    int sec = diff / 1000;
    int min = sec / 60;
    sec = sec - min * 60;

    String minutes = "";
    if(min < 10){minutes += "0";}
    minutes += String(min);

    String seconds = "";
    if(sec < 10){seconds += "0";}
    seconds += String(sec);

    if(input.length() < code.length()){
      if(digitalRead(i0) == LOW){input += "0"; update();}
      if(digitalRead(i1) == LOW){input += "1"; update();}
      if(digitalRead(i2) == LOW){input += "2"; update();}
      if(digitalRead(i3) == LOW){input += "3"; update();}
      if(digitalRead(i4) == LOW){input += "4"; update();}
      if(digitalRead(i5) == LOW){input += "5"; update();}
      if(digitalRead(i6) == LOW){input += "6"; update();}
      if(digitalRead(i7) == LOW){input += "7"; update();}
      if(digitalRead(i8) == LOW){input += "8"; update();}
      if(digitalRead(i9) == LOW){input += "9"; update();}
    }
    else{
      if(input.equals(code)){
        active = false;
        lcd.setCursor(7, 0);
        lcd.print(':');
        lcd.setCursor(0, 0);
        lcd.print('/');
        lcd.setCursor(15, 0);
        lcd.print('/');
        lcd.setCursor(0, 1);
        lcd.print('/');
        lcd.setCursor(15, 1);
        lcd.print('/');   
      }
      else {
        input = "";
        update();
      }
    }

    if(prev_sec != sec && active){
      prev_sec = sec;

      lcd.setCursor(0, 0);
      lcd.print('#');
      lcd.setCursor(15, 0);
      lcd.print('#');

      lcd.setCursor(5, 1);
      lcd.print("-----");
      lcd.setCursor(5, 1);
      lcd.print(input);

      lcd.setCursor(5, 0);
      lcd.print(minutes);

      lcd.setCursor(7, 0);
      if(sec % 2 == 0){
        lcd.print(':');
        digitalWrite(LED_BUILTIN, HIGH);
      }
      else{
        lcd.print(' ');
        digitalWrite(LED_BUILTIN, LOW);
      }

      lcd.setCursor(8, 0);
      lcd.print(seconds);

      lcd.setCursor(0, 1);
      lcd.print('#');
      lcd.setCursor(15, 1);
      lcd.print('#');
    }
    else if(end <= millis()){
      lcd.setCursor(0, 0);
      lcd.print('!');
      lcd.setCursor(15, 0);
      lcd.print('!');
      lcd.setCursor(0, 1);
      lcd.print('!');
      lcd.setCursor(15, 1);
      lcd.print('!');    
    }
    delay(10);
  }
  else if(end <= millis()){
  lcd.setCursor(0, 0);
  lcd.print('!');
  lcd.setCursor(15, 0);
  lcd.print('!');
  lcd.setCursor(0, 1);
  lcd.print('!');
  lcd.setCursor(15, 1);
  lcd.print('!');
  delay(100);
}
}
