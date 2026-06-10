#include <LiquidCrystal.h>

LiquidCrystal lcd(12,11,10,9,A0,A3);

const int pirPin = 2;

const int trigPin = 3;
const int echoPin = 4;

const int greenLED = 5;
const int yellowLED = 6;
const int redLED = 7;

const int buzzer = 8;

const int tempPin = A1;
const int ldrPin = A2;

void setup()
{
  lcd.begin(16,2);

  pinMode(pirPin, INPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(buzzer, OUTPUT);

  lcd.print("SMART CITY");
  lcd.setCursor(0,1);
  lcd.print("SYSTEM");
  delay(2000);
  lcd.clear();
}

void loop()
{
  int motion = digitalRead(pirPin);

  int tempReading = analogRead(tempPin);

  float voltage = tempReading * 5.0 / 1023.0;
  float tempC = (voltage - 0.5) * 100.0;

  int ldrValue = analogRead(ldrPin);

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);

  float distance = duration * 0.034 / 2;

  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);

  noTone(buzzer);

  // Priority 1 Security
  if(motion == HIGH)
  {
    digitalWrite(redLED, HIGH);
    tone(buzzer,1500);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("SECURITY ALERT");
    lcd.setCursor(0,1);
    lcd.print("MOTION FOUND");
  }

  // Priority 2 Traffic
  else if(distance < 10)
  {
    digitalWrite(yellowLED, HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("TRAFFIC HIGH");
    lcd.setCursor(0,1);
    lcd.print("CONTROL NEED");
  }

  // Priority 3 Temperature
  else if(tempC > 35)
  {
    digitalWrite(redLED, HIGH);
    tone(buzzer,1200);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("TEMP ALERT");
    lcd.setCursor(0,1);
    lcd.print("CITY HOT");
  }

  // Priority 4 Night Mode
  else if(ldrValue < 500)
  {
    digitalWrite(yellowLED, HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("STREET LIGHT");
    lcd.setCursor(0,1);
    lcd.print("NIGHT MODE");
  }

  // Normal
  else
  {
    digitalWrite(greenLED, HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("SMART CITY");

    lcd.setCursor(0,1);
    lcd.print("ALL OK");
  }

  delay(500);
}