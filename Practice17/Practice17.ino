#include <LiquidCrystal.h>

#define pb 7
const int RS = 11, EN = 12, D4 = 2, D5 = 3, D6 = 4, D7 = 5;
LiquidCrystal lcd(RS, EN, D4, D5, D6, D7);

byte heart[] = {
  B00110,
  B01111,
  B11010,
  B11111,
  B11010,
  B11010,
  B01111,
  B00110
};

void setup()
{
  lcd.begin(16, 2);
  pinMode(pb, INPUT);
}

void loop()
{
  int pbState = digitalRead(pb);

  if (pbState == HIGH) {
    lcd.setCursor(0, 0);
    lcd.print("TAKBIRRR");
    lcd.createChar(0, heart);
    lcd.setCursor(15, 0);
    lcd.write((byte)0);
  }
  else {
    lcd.clear();
  }
}
