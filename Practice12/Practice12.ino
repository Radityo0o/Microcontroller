#include <Keypad.h>
#include <TM1637Display.h>

#define CLK 11
#define DIO 10

TM1637Display display = TM1637Display(CLK, DIO);

const int ROW_NUM = 4;
const int COLUMN_NUM = 4;

char keys[ROW_NUM][COLUMN_NUM] = {
  {'1', '4', '7', '*'},
  {'2', '5', '8', '0'},
  {'3', '6', '9', '#'},
  {'A', 'B', 'C', 'D'}
};

byte pin_rows[ROW_NUM] = {9, 8, 7, 6};
byte pin_column[COLUMN_NUM] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM);

char inputBuffer[4] = {' ', ' ', ' ', ' '}; // Start with blanks
int inputIndex = 0;

void setup() {
  Serial.begin(9600);
  display.setBrightness(0x0f);
  display.clear();
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    Serial.println(key);

    // Store key in buffer (overwrite oldest if full)
    inputBuffer[inputIndex] = key;
    inputIndex = (inputIndex + 1) % 4;

    // Convert buffer to segments
    uint8_t segments[4];
    for (int i = 0; i < 4; i++) {
      segments[i] = encodeChar(inputBuffer[i]);
    }

    display.setSegments(segments);
  }
}

// Function to encode any character to 7-segment
uint8_t encodeChar(char c) {
  switch (c) {
    case '0': return display.encodeDigit(0);
    case '1': return display.encodeDigit(1);
    case '2': return display.encodeDigit(2);
    case '3': return display.encodeDigit(3);
    case '4': return display.encodeDigit(4);
    case '5': return display.encodeDigit(5);
    case '6': return display.encodeDigit(6);
    case '7': return display.encodeDigit(7);
    case '8': return display.encodeDigit(8);
    case '9': return display.encodeDigit(9);
    case 'A': return SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G;
    case 'B': return SEG_C | SEG_D | SEG_E | SEG_F | SEG_G;
    case 'C': return SEG_A | SEG_D | SEG_E | SEG_F;
    case 'D': return SEG_B | SEG_C | SEG_D | SEG_E | SEG_G;
    case '*': return SEG_A | SEG_C | SEG_E | SEG_G;
    case '#': return SEG_B | SEG_C | SEG_E | SEG_F | SEG_G;
    default:  return 0x00; // blank for unsupported characters
  }
}
