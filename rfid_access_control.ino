#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

#define RST_PIN   9
#define SS_PIN    10
#define BUZZER    6
#define GREEN_LED 4
#define RED_LED   5
#define SERVO_PIN 3

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo doorLock;

// Registered cards: {UID, Name}
struct Card {
  String uid;
  String name;
};

Card authorizedCards[] = {
  {"A1B2C3D4", "Mohamad Natafgi"},
  {"11223344", "Ahmad Hassan"},
  {"AABBCCDD", "Sara Khalil"}
};

int totalCards = sizeof(authorizedCards) / sizeof(authorizedCards[0]);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  lcd.init();
  lcd.backlight();

  doorLock.attach(SERVO_PIN);
  doorLock.write(0); // locked position

  pinMode(BUZZER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("  Access System ");
  lcd.setCursor(0, 1);
  lcd.print(" Scan your card ");
  delay(2000);
  lcd.clear();
  showIdle();
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  String uid = getUID();
  Serial.println("Card UID: " + uid);

  String name = findCardOwner(uid);

  if (name != "") {
    grantAccess(name);
  } else {
    denyAccess();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(2000);
  showIdle();
}

String getUID() {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  return uid;
}

String findCardOwner(String uid) {
  for (int i = 0; i < totalCards; i++) {
    if (authorizedCards[i].uid == uid) {
      return authorizedCards[i].name;
    }
  }
  return "";
}

void grantAccess(String name) {
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Welcome,");
  lcd.setCursor(0, 1);
  lcd.print(name.substring(0, 16));

  tone(BUZZER, 1000, 200);
  delay(300);
  tone(BUZZER, 1500, 200);

  doorLock.write(90); // unlock
  delay(3000);
  doorLock.write(0);  // lock again

  digitalWrite(GREEN_LED, LOW);
}

void denyAccess() {
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Access Denied  ");
  lcd.setCursor(0, 1);
  lcd.print(" Unknown Card   ");

  tone(BUZZER, 300, 1000);
  delay(2000);

  digitalWrite(RED_LED, LOW);
}

void showIdle() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("  Access System ");
  lcd.setCursor(0, 1);
  lcd.print(" Scan your card ");
}
