#include <TM1637Display.h>

#define CLK 2
#define DIO 3

TM1637Display display = TM1637Display(CLK, DIO);

void setup() {
  display.clear();
  display.setBrightness(0x0f);
}

void loop() {
  int n;
  /*for (n = 0; n <= 9999; n++) {
    display.showNumberDec(n);
    delay(1);
  }
  display.clear();
  */
  for (n = 9998; n > 0; n--) {
    display.showNumberDec(n);
    delay(1);
  }
  display.clear();
}
