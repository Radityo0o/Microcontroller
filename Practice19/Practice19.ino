#include <LiquidCrystal.h>

const int RS = 11, EN = 12, D4 = 2, D5 = 3, D6 = 4, D7 = 5;
const int potPin = A0;

LiquidCrystal lcd(RS, EN, D4, D5, D6, D7);

void setup()
{
  lcd.begin(16, 2);
  Serial.begin(9600);
}

void loop()
{
  int anval = analogRead(potPin);
  float voltage = anval * (5.0 / 1023.0);

  // Serial Monitor Display
  Serial.print("Voltage: ");
  Serial.println(voltage, 2);

  // 1602A Display
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Voltage: ");
  lcd.setCursor(0, 1);
  lcd.print(voltage);
  lcd.print(" V");
}
