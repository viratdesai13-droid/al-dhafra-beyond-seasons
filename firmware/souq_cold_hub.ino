#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>
#include <DHT.h>

// Standard 16-pin LCD wiring: (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(22, 24, 26, 28, 30, 32);

// Sensor & Actuator Pins
#define SS_PIN 53
#define RST_PIN 5
#define DHTPIN 2
#define DHTTYPE DHT11
#define TRIG_PIN 9
#define ECHO_PIN 10
#define BUZZER_PIN 8
#define GREEN_LED 6
#define RED_LED 7
#define ZONE_BTN 4

// Targeted Sensing Range (3 cm to 5 cm)
const int MIN_DIST = 3;
const int MAX_DIST = 5;

MFRC522 rfid(SS_PIN, RST_PIN);
DHT dht(DHTPIN, DHTTYPE);

// System Variables
int crateCount = 0;
int currentZone = 0; // 0 = Freezer (-18C), 1 = Chiller (3.5C), 2 = Dry Vault (Live DHT11)
bool cratePresent = false;
float lastValidTemp = 22.0;
unsigned long lastDisplayUpdate = 0;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(ZONE_BTN, INPUT_PULLUP);

  dht.begin();
  lcd.begin(16, 2);

  // Startup Welcome Screen
  digitalWrite(GREEN_LED, HIGH);
  lcd.setCursor(0, 0);
  lcd.print("SOUQ BEYOND");
  lcd.setCursor(0, 1);
  lcd.print("AL DHAFRA HUB");
  tone(BUZZER_PIN, 1200, 150);
  delay(2000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("TAP PRODUCER ID");
  lcd.setCursor(0, 1);
  lcd.print("OR LOAD CRATE...");
  delay(1500);
}

void loop() {
  // 1. RFID SCANNER: Producer Pass (SBS-2026-LD) or Batch Provenance (BCH-26-310)
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    tone(BUZZER_PIN, 1500, 120);
    lcd.clear();

    if (rfid.uid.uidByte[0] % 2 == 0) {
      lcd.setCursor(0, 0);
      lcd.print("ID: SBS-2026-LD");
      lcd.setCursor(0, 1);
      lcd.print("Fatima (Liwa)");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("BCH-26-310: OK");
      lcd.setCursor(0, 1);
      lcd.print("ADAFSA GRADE A");
    }

    delay(2200);
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }

  // 2. ZONE TOGGLE BUTTON: Cycle through the 3 Solar Cold-Hub Zones
  if (digitalRead(ZONE_BTN) == LOW) {
    currentZone = (currentZone + 1) % 3;
    tone(BUZZER_PIN, 900, 80);
    delay(250);
  }

  // 3. FAST ULTRASONIC SENSOR: Checks ~20 times/sec between 3 cm and 5 cm
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 6000);
  int distance = duration * 0.034 / 2;

  if (distance >= MIN_DIST && distance <= MAX_DIST && !cratePresent) {
    crateCount++;
    cratePresent = true;
    tone(BUZZER_PIN, 1100, 150);
  } else if (distance < MIN_DIST || distance > MAX_DIST) {
    cratePresent = false;
  }

  // 4. UPDATE LCD, TEMP & ALARMS EVERY 400ms (Prevents screen flicker)
  if (millis() - lastDisplayUpdate >= 400) {
    lastDisplayUpdate = millis();

    float readTemp = dht.readTemperature();
    if (!isnan(readTemp)) {
      lastValidTemp = readTemp;
    }

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Crates:");
    lcd.print(crateCount);
    lcd.print(" AED:");
    lcd.print(crateCount * 65); // 65% upfront payout on AED 100 crate

    lcd.setCursor(0, 1);
    if (currentZone == 0) {
      lcd.print("Z1 Freezer:-18C");
    } else if (currentZone == 1) {
      lcd.print("Z2 Chiller: 3.5C");
    } else {
      lcd.print("Z3 Vault: ");
      lcd.print(lastValidTemp, 1);
      lcd.print("C");
    }

    // Spoilage Alert (> 28.0 C)
    if (lastValidTemp > 28.0) {
      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      tone(BUZZER_PIN, 2000, 150);
    } else {
      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);
    }
  }

  delay(45);
}
