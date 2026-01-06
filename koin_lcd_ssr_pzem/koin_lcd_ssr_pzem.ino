#include <ESP8266WiFi.h>
#include <LiquidCrystal_I2C.h>
#include <PZEM004Tv30.h>
#include <Timer.h>

// Pin Definitions
const int COIN_ACCEPTOR_PIN = 2;
const int SSR_PIN = 13;

// Initialize components
LiquidCrystal_I2C lcd(0x27, 16, 2);
PZEM004Tv30 pzem(14, 12); // RX, TX
Timer timer;

// Variables
volatile int coinCount = 0;
float energyConsumed = 0.0;
unsigned long chargeStartTime = 0;
bool charging = false;

void setup() {
  // Initialize Serial
  Serial.begin(115200);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Insert Coins");

  // Initialize Pins
  pinMode(COIN_ACCEPTOR_PIN, INPUT);
  pinMode(SSR_PIN, OUTPUT);
  digitalWrite(SSR_PIN, LOW);

  // Attach interrupt for coin acceptor
  attachInterrupt(digitalPinToInterrupt(COIN_ACCEPTOR_PIN), coinInserted, RISING);
  
  // Initialize Timer
  timer.every(1000, updateLCD);
}

void loop() {
  timer.update();
  
  if (charging) {
    float voltage = pzem.voltage();
    float current = pzem.current();
    energyConsumed += (voltage * current) / 3600; // Energy in watt-seconds

    // Check if the charging session should end
    if (millis() - chargeStartTime >= calculateChargeDuration() || energyConsumed >= calculateChargeEnergy()) {
      stopCharging();
    }
  }
}

void coinInserted() {
  coinCount++;
}

unsigned long calculateChargeDuration() {
  // Calculate charge duration based on the number of coins
  return coinCount * 60000; // Example: 1 coin = 1 minute
}

float calculateChargeEnergy() {
  // Calculate charge energy based on the number of coins
  return coinCount * 10.0; // Example: 1 coin = 10 watt-seconds
}

void startCharging() {
  charging = true;
  chargeStartTime = millis();
  digitalWrite(SSR_PIN, HIGH);
}

void stopCharging() {
  charging = false;
  digitalWrite(SSR_PIN, LOW);
  energyConsumed = 0.0;
  coinCount = 0;
  lcd.setCursor(0, 0);
  lcd.print("Insert Coins    ");
}

void updateLCD() {
  lcd.setCursor(0, 1);
  if (charging) {
    lcd.print("Charging: ");
    lcd.print((millis() - chargeStartTime) / 1000);
    lcd.print("s ");
  } else {
    lcd.print("Coins: ");
    lcd.print(coinCount);
  }
}
