#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>
#include <Wire.h>
#include "RTClib.h"

// -------------------- Pin Definitions --------------------
#define SS_PIN 10
#define RST_PIN 7
#define CONTRAST_PIN 9 // LCD contrast via PWM
#define LCD_RS 6
#define LCD_E 5
#define LCD_D4 4
#define LCD_D5 3
#define LCD_D6 2
#define LCD_D7 8

// -------------------- Initialize Components --------------------
LiquidCrystal lcd(LCD_RS, LCD_E, LCD_D4, LCD_D5, LCD_D6, LCD_D7);
MFRC522 mfrc522(SS_PIN, RST_PIN);
RTC_DS1307 rtc;

// -------------------- Fixed Teacher UID --------------------
byte teacherUID[4] = {0x44, 0x74, 0xBB, 0x02}; // Replace with your actual UID

// -------------------- Student Data Structure --------------------
struct Student {
  byte uid[4];
  unsigned long firstScanTime;
};

Student students[10]; // Up to 10 students
int studentCount = 0;

// -------------------- Helper Functions --------------------
String formatTime(DateTime now) {
  int hour = now.hour();
  String ampm = "AM";
  if (hour >= 12) {
    ampm = "PM";
    if (hour > 12) hour -= 12;
  }
  if (hour == 0) hour = 12;
  String timeStr = String(hour) + ":" +
                   (now.minute() < 10 ? "0" : "") + String(now.minute()) + ":" +
                   (now.second() < 10 ? "0" : "") + String(now.second()) + " " + ampm;
  return timeStr;
}

String formatDate(DateTime now) {
  return String(now.day()) + "/" + String(now.month()) + "/" + String(now.year());
}

void printToExcel(String uidStr, String name) {
  DateTime now = rtc.now();
  String timeStr = formatTime(now);
  String dateStr = formatDate(now);
  Serial.println(uidStr + "," + name + "," + timeStr + "," + dateStr);
}

void processCard(byte cardUID[]) {
  String uidStr = "";
  for (byte i = 0; i < 4; i++) {
    uidStr += String(cardUID[i], HEX);
    if (i < 3) uidStr += " ";
  }
  uidStr.toUpperCase(); // Make UID uppercase

  // -------------------- Teacher Card --------------------
  if (memcmp(cardUID, teacherUID, 4) == 0) {
    lcd.clear();
    lcd.print("Teacher Scanned");
    Serial.println("✅ Access Granted: TEACHER");
    printToExcel(uidStr, "TEACHER");
    delay(2000);
    lcd.clear();
    lcd.print("Scan RFID...");
    return;
  }

  // -------------------- Check Existing Student --------------------
  for (int i = 0; i < studentCount; i++) {
    if (memcmp(cardUID, students[i].uid, 4) == 0) {
      lcd.clear();
      lcd.print("Student Scanned");
      Serial.println("✅ Access Granted: STUDENT");
      printToExcel(uidStr, "STUDENT");
      delay(2000);
      lcd.clear();
      lcd.print("Scan RFID...");
      return;
    }
  }

  // -------------------- New Student --------------------
  if (studentCount < 10) {
    memcpy(students[studentCount].uid, cardUID, 4);
    students[studentCount].firstScanTime = millis();
    lcd.clear();
    lcd.print("New Student Added");
    Serial.println("✅ NEW STUDENT ADDED!");
    printToExcel(uidStr, "NEW STUDENT");
    studentCount++;
    delay(2000);
    lcd.clear();
    lcd.print("Scan RFID...");
  } else {
    lcd.clear();
    lcd.print("Limit Reached!");
    Serial.println("⚠️ Student Limit Reached!");
    delay(2000);
    lcd.clear();
    lcd.print("Scan RFID...");
  }
}

// -------------------- Setup --------------------
void setup() {
  Serial.begin(9600);
  analogWrite(CONTRAST_PIN, 100); // Set LCD contrast
  SPI.begin(); // Start SPI for RFID
  mfrc522.PCD_Init(); // Init RFID reader
  lcd.begin(16, 2);
  lcd.print("Scan RFID...");

  if (!rtc.begin()) {
    lcd.clear();
    lcd.print("RTC Error!");
    while (1); // Halt if RTC not found
  }

  // Print CSV headers
  Serial.println("UID,Name,Time,Date");
}

// -------------------- Main Loop --------------------
void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  Serial.print("Card UID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10   ? "0" : "");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  processCard(mfrc522.uid.uidByte);

  mfrc522.PICC_HaltA(); // Stop reading
}
