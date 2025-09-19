#include <TM1637Display.h>

#define CLK 2
#define DIO 3
TM1637Display display(CLK, DIO);
int i = 0;
int j = 0;

void setup() {
  display.setBrightness(0x0f);
}

void loop() {
  for (int i = 0; i < 60; i++) {
    display.showNumberDecEx(i, 0b11100000, false, 2, 2);
    delay(1);
    if (i >= 59) {
      display.showNumberDecEx(j, 0b11100000, false, 2, 0);
      delay(1);
      j++;
    } if (j >= 23) {
      j = 0;
      i = 0;
    }
  }
}
