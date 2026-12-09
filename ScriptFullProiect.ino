#include <LiquidCrystal.h>

// LCD în mod 4 biți: RS, E, D4, D5, D6, D7
// RW -> GND, D0-D3 neconectate
LiquidCrystal lcd(7, 8, 9, 10, 11, 13);

// Pini pentru LED-uri (în ordine de la stânga la dreapta)
const int ledPins[4] = {2, 3, 4, 5};

// Pini pentru butoane
const int btnPins[4] = {A0, A2, A3, 6};

// Pin pentru buzzer
const int buzzerPin = 12;

// Note muzicale diferite pentru fiecare culoare (Hz)
const int tones[4] = {262, 330, 392, 523};

const int MAX_LEVEL = 50;
int sequence[MAX_LEVEL];
int currentLevel = 1;

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(btnPins[i], INPUT_PULLUP);
  }
  pinMode(buzzerPin, OUTPUT);

  // Pin analogic rămas liber pentru numere aleatorii
  randomSeed(analogRead(A1));

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Hello, Player!");
  delay(2000);
  lcd.clear();

  startNewGame();
}

void loop() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Level: ");
  lcd.print(currentLevel);

  showSequence();

  if (getPlayerInput()) {
    currentLevel++;
    if (currentLevel > MAX_LEVEL) {
      playVictory();
      startNewGame();
    } else {
      delay(600);
    }
  } else {
    playGameOver();
    startNewGame();
  }
}

void startNewGame() {
  currentLevel = 1;
  for (int i = 0; i < MAX_LEVEL; i++) {
    sequence[i] = random(0, 4);
  }
  for (int i = 0; i < 4; i++) {
    lightLedAndTone(i, 120);
  }
  delay(800);
}

void showSequence() {
  for (int i = 0; i < currentLevel; i++) {
    int color = sequence[i];
    lightLedAndTone(color, 400);
    delay(200);
  }
}

bool getPlayerInput() {
  for (int i = 0; i < currentLevel; i++) {
    int pressed = waitForButtonPress();
    if (pressed != sequence[i]) {
      return false;
    }
  }
  return true;
}

int waitForButtonPress() {
  while (true) {
    for (int i = 0; i < 4; i++) {
      if (digitalRead(btnPins[i]) == LOW) {
        digitalWrite(ledPins[i], HIGH);
        tone(buzzerPin, tones[i]);
        delay(50);

        while (digitalRead(btnPins[i]) == LOW) {
          delay(10);
        }

        digitalWrite(ledPins[i], LOW);
        noTone(buzzerPin);
        delay(50);
        return i;
      }
    }
  }
}

void lightLedAndTone(int index, int duration) {
  digitalWrite(ledPins[index], HIGH);
  tone(buzzerPin, tones[index], duration);
  delay(duration);
  digitalWrite(ledPins[index], LOW);
}

void playGameOver() {
  for (int repeat = 0; repeat < 3; repeat++) {
    for (int i = 0; i < 4; i++) digitalWrite(ledPins[i], HIGH);
    tone(buzzerPin, 150, 200);
    delay(250);
    for (int i = 0; i < 4; i++) digitalWrite(ledPins[i], LOW);
    delay(200);
  }
  delay(800);
}

void playVictory() {
  int melody[4] = {523, 659, 784, 1047};
  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPins[i], HIGH);
    tone(buzzerPin, melody[i], 200);
    delay(220);
    digitalWrite(ledPins[i], LOW);
  }
  delay(1000);
}