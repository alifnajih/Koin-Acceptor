/************************************************************************************
 *  My Channel: https://www.youtube.com/c/TeachMeSomething  Visit for More Project Videos
 *  
 *  *********************************************************************************
 *  Preferences--> Aditional boards Manager URLs : 
 *  For NodeMCU:
 *  https://arduino.esp8266.com/stable/package_esp8266com_index.json
 *  
 *  *********************************************************************************/
#include <PZEM004Tv30.h>
#include <LiquidCrystal_I2C.h>

const int  SSR_PIN = 2;

LiquidCrystal_I2C lcd(0x27, 16, 2); // Alamat I2C bisa berbeda, sesuaikan dengan alamat LCD Anda

PZEM004Tv30 pzem1(14, 12); // GPIO14(D5) to Tx PZEM004; GPIO12(D6) to Rx PZEM004
//PZEM004Tv30 pzem1(Serial2,16, 17); // GPIO14(D5) to Tx PZEM004; GPIO12(D6) to Rx PZEM004
float VOLTAGE, CURRENT, POWER, energy1, Freq, pf1, va1, VAR1;

void setup() 
{
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  pinMode(SSR_PIN, OUTPUT);
  digitalWrite(SSR_PIN, LOW);
  lcd.print("Mengukur...");
  Serial.println("\nFZEM004T Testing");
}

void loop() 
{
  VOLTAGE = pzem1.voltage();
  VOLTAGE = zeroIfNan(VOLTAGE);
  CURRENT = pzem1.current();
  CURRENT = zeroIfNan(CURRENT);
  POWER = pzem1.power();
  POWER = zeroIfNan(POWER);
  energy1 = pzem1.energy() / 1000; //kwh
  energy1 = zeroIfNan(energy1);
  Freq = pzem1.frequency();
  Freq = zeroIfNan(Freq);
  pf1 = pzem1.pf();
  pf1 = zeroIfNan(pf1);
  if (pf1 == 0) 
  va1 = 0;
  else 
  va1 = POWER / pf1;
  
  if (pf1 == 0) 
  VAR1 = 0;
  else
  VAR1 = POWER / pf1 * sqrt(1-sq(pf1));
  delay(1000);

  Serial.println("");
  Serial.printf("Voltage        : %.2f\ V\n", VOLTAGE);
  Serial.printf("Current        : %.2f\ A\n", CURRENT);
  Serial.printf("Power Active   : %.2f\ W\n", POWER);
  Serial.printf("Frequency      : %.2f\ Hz\n", Freq);
  Serial.printf("Cosine Phi     : %.2f\ PF\n", pf1);
  Serial.printf("Energy         : %.2f\ kWh\n", energy1);
  Serial.printf("Apparent Power : %.2f\ VA\n", va1);
  Serial.printf("Reactive Power : %.2f\ VAR\n", VAR1);
  Serial.printf("---------- END ----------");
  Serial.println("");

  Serial.println("SSR ON");
  lcd.setCursor(0, 2);
  lcd.print("SSR ON");
  digitalWrite(SSR_PIN, HIGH);
  lcd.clear();
  delay(30000);

  Serial.println("SSR OFF");
  lcd.setCursor(0, 2);
  lcd.print("SSR OFF");
  digitalWrite(SSR_PIN, HIGH);
  lcd.clear();
  delay(30000);

  lcd.setCursor(0, 0);
  lcd.print("Volt: ");
  lcd.print(VOLTAGE);
  lcd.print("v");

  lcd.setCursor(0, 0);
  lcd.print("Arus: ");
  lcd.print(CURRENT);
  lcd.print("A");
  delay(2000);
}



float zeroIfNan(float v) 
{
  if (isnan(v)) 
  v = 0;
  return v;
}

