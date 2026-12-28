# Arduino Home Security System

An Arduino-based home security system with password authentication, motion detection, an alarm, and a servo-controlled door.

## Features

- 4x4 keypad password authentication
- 16x2 LCD display
- PIR motion detection
- Servo-controlled door
- Red and green status LEDs
- Buzzer alarm
- Automatic door relocking
- Password reset function

## Components

- Arduino Uno
- 16x2 LCD display
- 4x4 keypad
- PIR motion sensor
- Servo motor
- Buzzer
- Red LED
- Green LED
- Breadboard and jumper wires

## Pin Connections

| Component | Arduino Pin |
|---|---|
| LCD RS | A0 |
| LCD Enable | A1 |
| LCD D4 | A2 |
| LCD D5 | A3 |
| LCD D6 | A4 |
| LCD D7 | A5 |
| Keypad rows | 2, 3, 4, 5 |
| Keypad columns | 6, 7, 8, 9 |
| Servo motor | 10 |
| PIR sensor | 1 |
| Buzzer | 11 |
| Red LED | 12 |
| Green LED | 13 |

## How It Works

When the system starts, the door remains locked and the LCD asks the user to enter a password.

- Enter the password using the keypad.
- Press `A` to submit the password.
- If the password is correct, the door unlocks for five seconds.
- If the password is incorrect, the red LED and buzzer activate.
- After the door relocks, the system becomes armed.
- If motion is detected while armed, the alarm activates.
- Entering the correct password stops the alarm and unlocks the door.
- Press `B` to clear the entered password.
Software and Libraries
This project was created using Arduino IDE 2.3.11.

## Required libraries:
- LiquidCrystal
- Keypad
- Servo

## How to Upload
1. Open home_security_system.ino in the Arduino IDE.
2. Connect the Arduino Uno to the computer.
3. Select the correct board and port.
4. Install the required libraries.
5. Upload the code to the Arduino.
6. Connect the components according to the pin connection table.
7. Test the system using the keypad and motion sensor.

## Future Improvements
- Add multiple passwords
- Add RFID access
- Add remote notifications
- Add a mobile app or web dashboard
- Store passwords more securely
- Add a battery backup
- Improve the physical door mechanism

## Disclaimer
This is an educational prototype and should not be used as a real home security system. The password is stored directly in the Arduino code and is not production-level secure.

## Default Password
1234

```text
1234
