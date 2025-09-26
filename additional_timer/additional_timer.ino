#include <TM1637Display.h>
#include <Keypad.h>

#define CLK 2
#define DIO 3
TM1637Display display(CLK, DIO);

#define NOTE_E5 659
#define NOTE_B4 494
#define NOTE_C5 523
#define NOTE_D5 587
#define NOTE_G4 392
#define NOTE_E4 330
#define NOTE_A4 440
#define NOTE_F4 349
#define NOTE_D4 294

const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'D','#','0','*'},
  {'C','9','8','7'},
  {'B','6','5','4'},
  {'A','3','2','1'}
};
byte rowPins[ROWS] = {36,34,32,30};
byte colPins[COLS] = {28,26,24,22};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const int START_BTN = 8, PAUSE_BTN = 9, RESET_BTN = 10, CLEAR_BTN = 11;
const int BUZZER = 46;
const int RED_LED = 48, YELLOW_LED = 50, GREEN_LED = 52;

int inputDigits[4] = {0,0,0,0};
int currentIndex = 0;

unsigned long totalSeconds = 0;
unsigned long initialSeconds = 0;

bool inputMode = true;
bool running = false;
bool paused = false;
bool buzzerOn = false;
unsigned long buzzerStart = 0;

unsigned long lastTick = 0;
const unsigned long TICK_INTERVAL = 200;

void setup() {
  display.setBrightness(0x0f);
  showTime(0,0);

  pinMode(START_BTN, INPUT);
  pinMode(PAUSE_BTN, INPUT);
  pinMode(RESET_BTN, INPUT);
  pinMode(CLEAR_BTN, INPUT);

  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  setLEDs(inputMode, false, false);

  Serial.begin(9600);
}

void loop() {
  handleButtons();
  if (inputMode) {
    handleKeypad();
  }
  handleTimer();
  handleBuzzer();
  delay(50);
}

void handleKeypad() {
  char key = keypad.getKey();
  if (!key) return;
  Serial.print("Key pressed: "); Serial.println(key);
  tone(BUZZER, 600);
  delay(50);
  noTone(BUZZER);

  if (key >= '0' && key <= '9') {
    inputDigits[currentIndex++] = key - '0';
    if (currentIndex >= 4) {
      unsigned int mins = inputDigits[0]*10 + inputDigits[1];
      unsigned int secs = inputDigits[2]*10 + inputDigits[3];
      totalSeconds = mins*60 + secs;
      initialSeconds = totalSeconds;
      showTime(mins, secs);
      currentIndex = 0;
      Serial.print("Time set: "); Serial.print(mins); Serial.print(":"); Serial.println(secs);
    } else {
      unsigned int partial = inputDigits[0]*1000 + inputDigits[1]*100 + inputDigits[2]*10 + inputDigits[3];
      display.showNumberDecEx(partial, 0b11100000, true, 4, 0);
    }
  }
}

void handleButtons() {
  if (isPressed(START_BTN)) {
    if (inputMode && totalSeconds > 0) {
      startTimer();
    } else if (!inputMode && !running) {
      resumeTimer();
    }
  } 
  else if (isPressed(PAUSE_BTN)) {
    if (running && !inputMode) togglePause();
  }
  else if (isPressed(RESET_BTN)) {
    if (!inputMode && paused && initialSeconds > 0) resetTimer();
  }
  else if (isPressed(CLEAR_BTN)) {
    if (!inputMode && !running && !paused) clearAll();
  }
}

void handleTimer() {
  if (running && !paused) {
    unsigned long now = millis();
    if (now - lastTick >= TICK_INTERVAL) {
      lastTick = now;
      if (totalSeconds > 0) {
        totalSeconds--;
        unsigned int m = totalSeconds / 60;
        unsigned int s = totalSeconds % 60;
        showTime(m, s);
      }
      if (totalSeconds == 0) {
        timerFinished();
      }
    }
  }
}

void handleBuzzer() {
  if (buzzerOn && millis() - buzzerStart >= 200) {
    stopBuzzer();
  }
}

void startTimer() {
  inputMode = false;
  running = true;
  paused = false;
  lastTick = millis();
  setLEDs(false, false, true); // green on
  Serial.println("Timer started");
}

void resumeTimer() {
  running = true;
  paused = false;
  lastTick = millis();
  setLEDs(false, false, true);
  Serial.println("Timer resumed");
}

void togglePause() {
  paused = !paused;
  if (paused) {
    setLEDs(false, true, false); // yellow on
    Serial.println("Timer paused");
  } else {
    setLEDs(false, false, true);
    lastTick = millis();
    Serial.println("Timer resumed");
  }
}

void resetTimer() {
  totalSeconds = initialSeconds;
  unsigned int m = totalSeconds / 60;
  unsigned int s = totalSeconds % 60;
  showTime(m, s);
  running = false;
  paused = false;
  inputMode = false; // still in timer mode but waiting to start
  setLEDs(true, false, false); // red on (ready)
  Serial.println("Timer reset");
}

void clearAll() {
  inputMode = true;
  running = false;
  paused = false;
  totalSeconds = 0;
  initialSeconds = 0;
  currentIndex = 0;
  for (int i=0;i<4;i++) inputDigits[i] = 0;
  showTime(0,0);
  setLEDs(true, false, false);
  Serial.println("Cleared to input mode");
}

/*void timerFinished() {
  running = false;
  buzzerOn = true;
  buzzerStart = millis();
  digitalWrite(BUZZER, HIGH);
  setLEDs(true, false, false);
  Serial.println("Timer finished, buzzer on");
}*/

void stopBuzzer() {
  digitalWrite(BUZZER, LOW);
  buzzerOn = false;
  clearAll();
  Serial.println("Buzzer off, back to input mode");
}

bool isPressed(int pin) {
  if (digitalRead(pin) == HIGH) {
    delay(200);
    if (digitalRead(pin) == HIGH) {
      while(digitalRead(pin) == HIGH);
      return true;
    }
  }
  return false;
}

void setLEDs(bool red, bool yellow, bool green) {
  digitalWrite(RED_LED, red ? HIGH : LOW);
  digitalWrite(YELLOW_LED, yellow ? HIGH : LOW);
  digitalWrite(GREEN_LED, green ? HIGH : LOW);
}

void showTime(unsigned int m, unsigned int s) {
  int displayValue = m * 100 + s;
  display.showNumberDecEx(displayValue, 0b11100000, true, 4, 0);
}

void playTetrisTheme() {
  int melody[] = {
    NOTE_E5, NOTE_B4, NOTE_C5, NOTE_D5,
    NOTE_C5, NOTE_B4, NOTE_A4, NOTE_A4,
    NOTE_C5, NOTE_E5, NOTE_D5, NOTE_C5,
    NOTE_B4, NOTE_C5, NOTE_D5, NOTE_E5,
    NOTE_C5, NOTE_A4, NOTE_A4
  };

  int noteDurations[] = {
    125, 125, 125, 125,
    125, 125, 125, 125,
    125, 125, 125, 125,
    125, 125, 125, 125,
    125, 125, 125
  };

  for (int i = 0; i < sizeof(melody)/sizeof(int); i++) {
    tone(BUZZER, melody[i]);
    delay(noteDurations[i]);
    noTone(BUZZER);
    delay(50); // short pause between notes
  }
}

void timerFinished() {
  running = false;
  buzzerOn = true;
  buzzerStart = millis();
  setLEDs(true, false, false);
  Serial.println("Timer finished, buzzer on");

  playTetrisTheme(); // 🎶 Play the theme
}
