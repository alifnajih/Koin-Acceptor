/*
Hak Cipta (c) 2021 Jakub Mandula

Contoh penggunaan satu modul PZEM dengan antarmuka Hardware Serial.
==================== ==============

Jika diinginkan, pegangan HardwareSerial dapat diteruskan ke konstruktor
yang kemudian akan digunakan untuk komunikasi dengan modul.

Perhatikan bahwa HardwareSerial ESP32 juga harus disertakan dengan RX dan TX
pin.

*/

#include <PZEM004Tv30.h>


#if !defined(PZEM_RX_PIN) && !defined(PZEM_TX_PIN)
#define PZEM_RX_PIN 16
#define PZEM_TX_PIN 17
#endif

#if !defined(PZEM_SERIAL)
#define PZEM_SERIAL Serial2
#endif


#if defined(ESP32)
/***************************
 * Inisialisasi ESP32
 * ---------------------
 * 
 * Antarmuka Serial ESP32 HW dapat dialihkan ke pin GPIO mana pun 
 * Disini kita menginisialisasi PZEM pada Serial2 dengan pin RX/TX 16 dan 17
 */
PZEM004Tv30 pzem(PZEM_SERIAL, PZEM_RX_PIN, PZEM_TX_PIN);
#elif defined(ESP8266)
/***************************
 * Inisialisasi ESP8266
 * ---------------------
 * 
 * Tidak semua papan Arduino dilengkapi dengan beberapa port Serial HW.
 * Serial2 misalnya tersedia di Arduino MEGA 2560 tetapi tidak di Arduino Uno!
 * Antarmuka Serial ESP32 HW dapat dialihkan ke pin GPIO mana pun 
 * Disini kita menginisialisasi PZEM pada Serial2 dengan pin default
 */
//PZEM004Tv30 pzem(Serial1);
#else
/***************************
 * Inisialisasi Arduino
 * ---------------------
 * 
 * Tidak semua papan Arduino dilengkapi dengan beberapa port Serial HW.
 * Serial2 misalnya tersedia di Arduino MEGA 2560 tetapi tidak di Arduino Uno!
 * Antarmuka Serial ESP32 HW dapat dialihkan ke pin GPIO mana pun 
 * Disini kita menginisialisasi PZEM pada Serial2 dengan pin default
 */
PZEM004Tv30 pzem(PZEM_SERIAL);
#endif

void setup() {
// Men-debug port serial   
 Serial.begin(115200);

// Batalkan komentar untuk mengatur ulang penghitung energi internal
// pzem.resetEnergy()
}

void loop() {
// Cetak alamat khusus PZEM
    Serial.print("Custom Address:");
    Serial.println(pzem.readAddress(), HEX);

// Membaca data dari sensor
    float voltage = pzem.voltage();
    float current = pzem.current();
    float power = pzem.power();
    float energy = pzem.energy();
    float frequency = pzem.frequency();
    float pf = pzem.pf();

// Periksa apakah datanya valid
    if(isnan(voltage)){
        Serial.println("Error reading voltage");
    } else if (isnan(current)) {
        Serial.println("Error reading current");
    } else if (isnan(power)) {
        Serial.println("Error reading power");
    } else if (isnan(energy)) {
        Serial.println("Error reading energy");
    } else if (isnan(frequency)) {
        Serial.println("Error reading frequency");
    } else if (isnan(pf)) {
        Serial.println("Error reading power factor");
    } else {

// Cetak nilainya ke konsol Serial
        Serial.print("Voltage: ");      Serial.print(voltage);      Serial.println("V");
        Serial.print("Current: ");      Serial.print(current);      Serial.println("A");
        Serial.print("Power: ");        Serial.print(power);        Serial.println("W");
        Serial.print("Energy: ");       Serial.print(energy,3);     Serial.println("kWh");
        Serial.print("Frequency: ");    Serial.print(frequency, 1); Serial.println("Hz");
        Serial.print("PF: ");           Serial.println(pf);

    }


    Serial.println();
    delay(2000);
}
