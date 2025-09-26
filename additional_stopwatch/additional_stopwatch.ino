#include <TM1637Display.h>

#define CLK 2
#define DIO 3
TM1637Display display(CLK, DIO);

#define START_BTN 8
#define PAUSE_BTN 9
#define RESET_BTN 10

#define red     48
#define yellow  50
#define green   52

int detik = 0;
int menit = 0;
bool timerRunning = false;

unsigned long lastUpdate = 0;
const unsigned long interval = 10;

void setup() {
  display.setBrightness(0x0f);
  display.showNumberDecEx(0, 0b11100000, true, 4, 0);

  pinMode(START_BTN, INPUT);
  pinMode(PAUSE_BTN, INPUT);
  pinMode(RESET_BTN, INPUT);

  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);

  digitalWrite(red, HIGH);
  digitalWrite(yellow, HIGH);
  digitalWrite(green, HIGH);

  Serial.begin(9600);
}

void loop() {
  if (digitalRead(START_BTN) == HIGH) {
    delay(200);
    timerRunning = true;
    Serial.println("Start pressed");
    digitalWrite(green, HIGH);
    digitalWrite(red, LOW);
    digitalWrite(yellow, LOW);
  }

  if (digitalRead(PAUSE_BTN) == HIGH) {
    delay(200);
    timerRunning = false;
    Serial.println("Pause pressed");
    digitalWrite(yellow, HIGH);
    digitalWrite(red, LOW);
    digitalWrite(green, LOW);
  }

  if (digitalRead(RESET_BTN) == HIGH) {
    if (timerRunning == false) {
      detik = 0;
      menit = 0;
      display.showNumberDecEx(0, 0b11100000, true, 4, 0);
      digitalWrite(red, HIGH);
      digitalWrite(yellow, LOW);
      digitalWrite(green, LOW);
      delay(100);
      digitalWrite(red, HIGH);
      digitalWrite(yellow, HIGH);
      digitalWrite(green, HIGH);
    }

    Serial.println("Reset pressed");
  }

  if (timerRunning) {
    unsigned long currentMillis = millis();

    if (currentMillis - lastUpdate >= interval) {
      lastUpdate = currentMillis;

      detik++;
      if (detik >= 60) {
        detik = 0;
        menit++;
        if (menit >= 60) {
          menit = 0;
        }
      }
    }

    int timeToDisplay = (menit * 100) + detik;
    display.showNumberDecEx(timeToDisplay, 0b11100000, true, 4, 0);
  }
}
