#include <Arduino.h>
#include <Servo.h>
int led1 = 13;
int led2 = 12;
Servo motor;

void setup() {
  // put your setup code here, to run once:
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(botton, INPUT);
  Serial.begin(9600);
  motor.attach(9);
}

void loop() {
  // put your main code here, to run repeatedly:
  int etat = digitalRead(botton);
  int dis1 = analogRead(A0);
  int dis2 = analogRead(A1);
  digitalWrite(led2, HIGH);
  long duration;
  bool majeur = true;
  
  while (dis1 < 20) {
      Serial.println("the door is opened");
      motor.write(360);
      delay(5000);
      digitalWrite(led1, HIGH);
      delay(5000);
      digitalWrite(led2, LOW);
  }
  
  if (dis2 == 0) {
      majeur = false;
      Serial.println("There is a problem with the motor");
      digitalWrite(led1, LOW);
  }
  
  if (dis1 < 0) {
      Serial.println("there is problem with the sensor, please click on the button to open the door!");
      digitalWrite(led1, LOW);
      
      while (majeur == false) {
        int etat = digitalRead(botton);
        if (etat == HIGH) {
            motor.write(360);
            delay(5000);
            digitalWrite(led1, HIGH);
            delay(5000);
            digitalWrite(led2, LOW);
            majeur = true;
        }
      }
  }
}
