#include <LiquidCrystal.h>
#include <Keypad.h>

const int RS = 11, EN = 12, D4 = 2, D5 = 3, D6 = 4, D7 = 5;
const int ROW_NUM     = 4;
const int COLUMN_NUM  = 4;

char keys[ROW_NUM][COLUMN_NUM] = {
  {'D', '#', '0', '*'},
  {'C', '9', '8', '7'},
  {'B', '6', '5', '4'},
  {'A', '3', '2', '1'}
};

byte pin_rows[ROW_NUM] = {52, 50, 48, 46};
byte pin_column[COLUMN_NUM] = {44, 42, 40, 38};

Keypad keypad = Keypad(makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM);
LiquidCrystal lcd(RS, EN, D4, D5, D6, D7);

int cursorColumn = 0;

void setup()
{
  lcd.begin(16, 2);
  Serial.begin(9600);
}

void loop()
{
  char key = keypad.getKey();

  if (key) {
    lcd.setCursor(cursorColumn, 0);
    lcd.print(key);

    cursorColumn++;
    if (cursorColumn >= 16) {
      lcd.clear();
      cursorColumn = 0;
    }
  }
}
