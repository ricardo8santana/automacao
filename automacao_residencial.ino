// C++ code
//
codigo do sistema completo /*const int ldrPin = A0;
const int tempPin = A4;
const int potR = A1;
const int potG = A3;
const int potB = A2;
const int buttonLedPin = 2;
const int buttonJanelaPin = 3;
const int ledR = 13;
const int ledG = 11;
const int ledB = 12;
const int servoPin = 6;*/
#include <Servo.h>
const int ldrPin = A0;
const int tempPin = A4;
const int potR = A1;
const int potG = A3;
const int potB = A2;
const int buttonLedPin = 2;
const int buttonJanelaPin = 3;
const int ledR = 13;
const int ledG = 11;
const int ledB = 12;
const int servoPin = 6;
Servo cortina;
void setup() 
{
  pinMode(ledR, OUTPUT);
  pinMode(ledG, OUTPUT);
  pinMode(ledB, OUTPUT);
  pinMode(buttonLedPin, INPUT);
  pinMode(buttonJanelaPin, INPUT);
  cortina.attach(servoPin);
  Serial.begin(9600);
}
void loop()
{
  int ldrValue = analogRead(ldrPin);
  int tempValue = analogRead(tempPin); // Sensor analógico de temperatura
  float temperatura = (tempValue * 5.0 / 1023.0 - 0.5) * 100; // LM35 ou similar
  bool ledManual = digitalRead(buttonLedPin) == LOW;
  bool cortinaManual = digitalRead(buttonJanelaPin) == LOW;
  int r = analogRead(potR) / 4;
  int g = analogRead(potG) / 4;
  int b = analogRead(potB) / 4;
  // Controle do LED RGB
  if (ldrValue < 500 || ledManual)
  {
    analogWrite(ledR, r);
    analogWrite(ledG, g);
    analogWrite(ledB, b);
  } 
  else 
  {
    analogWrite(ledR, 0);
    analogWrite(ledG, 0);
    analogWrite(ledB, 0);
  }
  // Controle da cortina com servo
  if (temperatura < 20 || cortinaManual) 
  {
    cortina.write(180); // Fecha cortina
  }
  else 
  {
    cortina.write(0); // Abre cortina
  }
  // Debug
  Serial.print("LDR: "); Serial.print(ldrValue);
  Serial.print(" | Temp: "); Serial.println(temperatura);
  delay(200);
}
}