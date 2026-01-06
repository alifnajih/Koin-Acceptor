#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <PZEM004Tv30.h>

// SSR pin
const int SSR_PIN = 13;

// Initialize the LCD with the I2C address 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);
PZEM004Tv30 pzem(14, 12);

void setup() {
  // Initialize serial communication
  Serial.begin(115200);

  // Initialize the LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");

  // Initialize the SSR pin
  pinMode(SSR_PIN, OUTPUT);
  digitalWrite(SSR_PIN, LOW); // Ensure SSR is off initially

  // Small delay to allow things to settle
  delay(2000);
}

void loop() {
  // Activate the SSR
  digitalWrite(SSR_PIN, HIGH);

  // Read values from the PZEM-004T sensor
  float voltage = pzem.voltage();
  float current = pzem.current();
  float power = pzem.power();
  float frequency = pzem.frequency();

  // Display the values on the LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(voltage, 1);
  lcd.print("V");

  lcd.setCursor(9, 0);
  lcd.print("I:");
  lcd.print(current, 2);
  lcd.print("A");

  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(power, 1);
  lcd.print("W");

  lcd.setCursor(9, 1);
  lcd.print("F:");
  lcd.print(frequency, 1);
  lcd.print("Hz");

  // Print the values to the serial monitor
  Serial.print("Voltage: "); Serial.print(voltage); Serial.println(" V");
  Serial.print("Current: "); Serial.print(current); Serial.println(" A");
  Serial.print("Power: "); Serial.print(power); Serial.println(" W");
  Serial.print("Frequency: "); Serial.print(frequency); Serial.println(" Hz");

  // Delay before the next reading
  delay(30000);
  
  // Deactivate the SSR (optional, depending on the use case)
  // digitalWrite(SSR_PIN, LOW);
}
