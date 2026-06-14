/*
 RFID Door Access System - Public Portfolio Version
 Student project supervised and technically supported by Hassan Abdulsalam Mohammed

 Notes:
 - Real RFID UID values were removed for public publishing.
 - Replace AUTHORIZED_UID with your own card UID before using the system.
*/

#include <SPI.h>
#include <MFRC522.h>
#include <EEPROM.h>
#include <LiquidCrystal_I2C.h>

#define BUZZER 13
#define DOOR_OPEN 8
#define DOOR_CLOSE 9
#define DOOR_SPEED 10
#define RFID_RST_PIN 48
#define RFID_SS_PIN 53
#define ADDR_IS_OPEN 10
#define ADDR_INIT_OPEN 11

LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 mfrc522(RFID_SS_PIN, RFID_RST_PIN);

// Public placeholder. Configure your own authorized RFID card UID locally.
byte AUTHORIZED_UID[4] = {0x00, 0x00, 0x00, 0x00};

void buzz(uint8_t type = 0) {
  digitalWrite(BUZZER, HIGH);
  if (type == 0) delay(50);
  else if (type == 1) delay(300);
  else delay(500);
  digitalWrite(BUZZER, LOW);
}

void defaultLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RFID Door Access");
  lcd.setCursor(0, 1);
  lcd.print("Scan RFID Card");
}

void openDoor() {
  analogWrite(DOOR_SPEED, 160);
  digitalWrite(DOOR_OPEN, HIGH);
  digitalWrite(DOOR_CLOSE, LOW);
  buzz();
  delay(100);
  buzz();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access Granted");
  lcd.setCursor(0, 1);
  lcd.print("Opening Door");
  delay(500);
  digitalWrite(DOOR_OPEN, LOW);
  digitalWrite(DOOR_CLOSE, LOW);
}

void closeDoor() {
  analogWrite(DOOR_SPEED, 160);
  digitalWrite(DOOR_OPEN, LOW);
  digitalWrite(DOOR_CLOSE, HIGH);
  buzz();
  delay(100);
  buzz();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Closing Door");
  delay(500);
  EEPROM.write(ADDR_IS_OPEN, 0);
  digitalWrite(DOOR_OPEN, LOW);
  digitalWrite(DOOR_CLOSE, LOW);
  defaultLCD();
}

bool isAuthorizedCard(MFRC522::Uid uid) {
  for (byte i = 0; i < 4; i++) {
    if (uid.uidByte[i] != AUTHORIZED_UID[i]) return false;
  }
  return true;
}

void setup() {
  Serial.begin(9600);
  pinMode(DOOR_OPEN, OUTPUT);
  pinMode(DOOR_CLOSE, OUTPUT);
  pinMode(DOOR_SPEED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();
  SPI.begin();
  mfrc522.PCD_Init();

  lcd.setCursor(0, 0);
  lcd.print("Starting System");
  lcd.setCursor(0, 1);
  lcd.print("Loading...");
  delay(1500);
  defaultLCD();
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  if (isAuthorizedCard(mfrc522.uid)) {
    Serial.println("Access granted");
    openDoor();
    delay(2000);
    closeDoor();
  } else {
    Serial.println("Access denied");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("Invalid Card");
    buzz(2);
    delay(2000);
    defaultLCD();
  }

  mfrc522.PICC_HaltA();
}
