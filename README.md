# RFID Access Control System

An Arduino-based entry system that grants or denies access based on RFID card authentication. When a registered card is scanned, the user's name is displayed on an LED screen and access is granted.

## How It Works

1. User scans their RFID card at the reader
2. The system checks the card ID against a list of registered users
3. If the card is recognized, the user's name appears on the LED display and the door is unlocked
4. If not recognized, access is denied and a red indicator lights up

## Components

- Arduino Uno
- RFID Reader (RC522)
- LED Display (16x2 LCD)
- Servo Motor (door lock)
- Red and Green LEDs
- Buzzer

## Technologies

- C++ (Arduino)
- SPI communication protocol
- MFRC522 library

## Circuit

The RFID module connects to the Arduino via SPI pins. The LCD display uses I2C. The servo motor controls the locking mechanism.
