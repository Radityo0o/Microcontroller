#include <Keypad.h>
#include <TM1637Display.h>
#define CLK 11
#define DIO 10

TM1637Display display = TM1637Display(CLK, DIO);

const uint8_t segmentA[] = {SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G};
const uint8_t segmentB[] = {SEG_C | SEG_D | SEG_E | SEG_F | SEG_G};
const uint8_t segmentC[] = {SEG_A | SEG_D | SEG_E | SEG_F};
const uint8_t segmentD[] = {SEG_B | SEG_C | SEG_D | SEG_E | SEG_G};
const uint8_t segmentH[] = {SEG_B | SEG_C | SEG_E | SEG_F | SEG_G};
const uint8_t segmentS[] = {SEG_A | SEG_C | SEG_E | SEG_G};

const int ROW_NUM = 4; //four rows
const int COLUMN_NUM = 4; //four columns

char keys[ROW_NUM][COLUMN_NUM] = {
  {'1', '4', '7', '*'},
  {'2', '5', '8', '0'},
  {'3', '6', '9', '#'},
  {'A', 'B', 'C', 'D'}
};

byte pin_rows[ROW_NUM] = {9, 8, 7, 6}; //connect to the row pinouts of the keypad
byte pin_column[COLUMN_NUM] = {5, 4, 3, 2}; //connect to the column pinouts of the keypad

Keypad keypad = Keypad( makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM );

void setup() {
  Serial.begin(9600);
  display.setBrightness(0x0f);
  display.clear();
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    Serial.println(key);
    if (key >= '0' && key <= '9') {
      int numVal = key - '0';
      display.showNumberDec(numVal, false, 4, 0);
    } else {
      const uint8_t segment;

      switch (key) {
        case 'A':
          display.setSegments(segmentA, 1, 3);
          break;
        case 'B':
          display.setSegments(segmentB, 1, 3);
          break;
        case 'C':
          display.setSegments(segmentC, 1, 3);
          break;
        case 'D':
          display.setSegments(segmentD, 1, 3);
          break;
        case '#':
          display.setSegments(segmentH, 1, 3);
          break;
        case '*':
          display.setSegments(segmentS, 1, 3);
          break;
        default:
          display.clear();
        }
      }
    }
  }
