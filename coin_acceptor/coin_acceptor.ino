
#include <LiquidCrystal_I2C.h>

const int COIN_PIN = 2; // Pin untuk membaca pulsa dari coin acceptor
volatile int coinCount = 0;

LiquidCrystal_I2C lcd (0x27, 16, 2);
void ICACHE_RAM_ATTR coinInterrupt() {
  coinCount++;
}

void setup() {
  // Memulai komunikasi serial
  Serial.begin(115200);
  lcd.init ();
  lcd.backlight();
  // Mengatur pin coin acceptor sebagai input
  pinMode(COIN_PIN, INPUT_PULLUP);

  // Mengatur interrupt pada pin coin acceptor
  attachInterrupt(digitalPinToInterrupt(COIN_PIN), coinInterrupt, FALLING);

  Serial.println("Coin acceptor siap.");
  lcd.setCursor (0, 0);
  lcd.print("Coin Acceptor Ok");
  delay(3000);
  lcd.clear ();
  lcd.setCursor (0, 0);
  lcd.print ("Menghitung.....");
}

void loop() {
  // Menampilkan jumlah koin yang diterima setiap 5 detik
  static int lastCount = 0;
  if (coinCount != lastCount) {
    Serial.print("Jumlah koin: ");
    Serial.println(coinCount);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("jumlah Koin: ");
    lcd.print(coinCount);
    lastCount = coinCount;
  }

  delay(1000); // Tunggu 1 detik
}
