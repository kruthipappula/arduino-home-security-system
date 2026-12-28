#include <LiquidCrystal.h>
#include <Keypad.h>
#include <Servo.h>

LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
Servo doorServo;


const int pirPin = 1;  // PIR OUT is connected to D1
const int buzzer = 11;
const int redLED = 12;
const int greenLED = 13;
const int servoPin = 10;

const int SERVO_CLOSED = 90;
const int SERVO_OPEN = 0;

const String password = "1234";
String enteredCode = "";

bool armed = false;
bool alarmActive = false;
bool alarmFlash = false;
bool doorUnlocked = false;
bool waitForPIRLow = false;

unsigned long lastFlash = 0;
unsigned long unlockTime = 0;

void showPrompt() {
  lcd.clear();

  if (alarmActive) {
    lcd.print("Alarm active");
  } else if (armed) {
    lcd.print("System armed");
  } else {
    lcd.print("Enter password");
  }

  lcd.setCursor(0, 1);
  for (unsigned int i = 0; i < enteredCode.length(); i++) {
    lcd.print('*');
  }
}

void grantAccess() {
  enteredCode = "";
  alarmActive = false;
  armed = false;
  doorUnlocked = true;
  unlockTime = millis();
  waitForPIRLow = (digitalRead(pirPin) == HIGH);

  digitalWrite(redLED, LOW);
  digitalWrite(buzzer, LOW);
  digitalWrite(greenLED, HIGH);
  doorServo.write(SERVO_OPEN);

  lcd.clear();
  lcd.print("Access granted");
  lcd.setCursor(0, 1);
  lcd.print("Door unlocked");
}

void denyAccess() {
  enteredCode = "";

  lcd.clear();
  lcd.print("Access denied");
  digitalWrite(redLED, HIGH);
  digitalWrite(buzzer, HIGH);
  delay(1000);

  digitalWrite(redLED, LOW);
  digitalWrite(buzzer, LOW);
  showPrompt();
}

void setup() {

  lcd.begin(16, 2);

  pinMode(pirPin, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  doorServo.attach(servoPin);
  delay(500);
  doorServo.write(SERVO_CLOSED);

  digitalWrite(buzzer, LOW);
  digitalWrite(redLED, LOW);
  digitalWrite(greenLED, LOW);

  lcd.print("PIR warming up");
  delay(5000);
  showPrompt();
}

void loop() {
  if (waitForPIRLow && digitalRead(pirPin) == LOW) {
    waitForPIRLow = false;
  }

  if (doorUnlocked && millis() - unlockTime >= 5000) {
    doorServo.write(SERVO_CLOSED);
    digitalWrite(greenLED, LOW);
    doorUnlocked = false;
    armed = true;
    showPrompt();
  }

  if (armed && !alarmActive && !waitForPIRLow &&
      digitalRead(pirPin) == HIGH) {
    alarmActive = true;
    enteredCode = "";
    lcd.clear();
    lcd.print("Motion detected");
    lcd.setCursor(0, 1);
    lcd.print("Enter code");
  }

  char key = keypad.getKey();

  if (key == 'B') {
    enteredCode = "";
    showPrompt();
  } else if (key == 'A') {
    if (enteredCode == password) {
      grantAccess();
    } else {
      denyAccess();
    }
  } else if (key >= '0' && key <= '9' && enteredCode.length() < 6) {
    enteredCode += key;
    showPrompt();
  }

  if (alarmActive && millis() - lastFlash >= 500) {
    lastFlash = millis();
    alarmFlash = !alarmFlash;
    digitalWrite(redLED, alarmFlash);
    digitalWrite(buzzer, alarmFlash);
  }
}