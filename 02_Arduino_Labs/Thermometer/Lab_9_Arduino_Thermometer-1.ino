#include <LiquidCrystal.h>

//www.elegoo.com
//2016.12.9

#include <LiquidCrystal.h>
int tempPin = 0;
//                BS  E  D4 D5  D6 D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
void setup()
{
  lcd.begin(16, 2);
  pinMode(4,OUTPUT);
  pinMode(5,OUTPUT);
  pinMode(6,OUTPUT);
}
void loop()
{
  int tempReading = analogRead(tempPin);
  // This is OK
  double tempK = log(10000.0 * ((1024.0 / tempReading - 1)));
  tempK = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * tempK * tempK )) * tempK );       //  Temp Kelvin
  float tempC = tempK - 273.15;            // Convert Kelvin to Celcius
float tempF = tempC * 9/5 + 32;

  // Display Temperature in C
  lcd.setCursor(0, 0);
  lcd.print("Temp         f  ");

  lcd.setCursor(6, 0);
  // Display Temperature in C
  lcd.print(tempF);

  delay(500);
  if(tempF>85)digitalWrite(4,HIGH);
  if(tempF<85)digitalWrite(4,LOW);
  if(tempF>85)digitalWrite(5,HIGH);
  if(tempF<85)digitalWrite(5,LOW);
}
