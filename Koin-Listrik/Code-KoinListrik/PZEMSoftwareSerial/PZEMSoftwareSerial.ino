#include <EEPROM.h>
#include <PZEM004Tv30.h>
#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>
#include "logic_program.h"

#define EEADDR 166
#define COIN 1000
#define PERKWH 1444.70
#define RELAY_PIN 7
#define RELAY_PIN_SUPPORT 5
#define RESET_PIN 3
#define BUZZER_PIN 8
#define INTERRUPT_COIN_PIN 2
#define MAX_COUNTER 2

#if defined(ESP32)
#error "Software Serial is not supported on the ESP32"
#endif

/* Use software serial for the PZEM
 * Pin 12 Rx (Connects to the Tx pin on the PZEM)
 * Pin 13 Tx (Connects to the Rx pin on the PZEM)
 */
#if!defined(PZEM_RX_PIN) && !defined(PZEM_TX_PIN)
#define PZEM_RX_PIN 10
#define PZEM_TX_PIN 9
#endif

void buzzer_fflop(bool set_on);
void intercept();

LiquidCrystal_I2C lcd(0x27, 16, 2);

int hold_reset = MAX_COUNTER; // seconds
bool is_buzzer = false;
bool is_started = false;
bool is_ready = false;

SoftwareSerial pzemSWSerial(PZEM_RX_PIN, PZEM_TX_PIN);
PZEM004Tv30 pzem(pzemSWSerial);
HistoryData hd;

// Read the data from the sensor
float voltage = 0;
float current = 0;
float power = 0;
float energy = 0;
float frequency = 0;
float pf = 0;

void setup() {
    // debugging serial
    Serial.begin(9600);
    initMyLCD();
    writeLCD(16, 0, 0, "  LISTRIK KOIN  ");
    writeLCD(16, 0, 1, "  by FAJARLABS  ");
    delay(2000);

    // relay pin relay
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(RELAY_PIN_SUPPORT, OUTPUT);
    // buzzer pin
    pinMode(BUZZER_PIN, OUTPUT);
    // coin acceptor interrupt
    pinMode(INTERRUPT_COIN_PIN, INPUT_PULLUP);
    pinMode(RESET_PIN, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(INTERRUPT_COIN_PIN), intercept, FALLING);
    delay(500);

    // set relay to low
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(RELAY_PIN_SUPPORT, LOW);
    delay(500);

    // tampilkan sisa daya
    hd = dapatkan_rekaman(EEADDR);
    Serial.print("Sisa kredit daya dalam detik : ");
    Serial.println(hd.sisa_kredit_daya_dalam_detik_temp);
    delay(500);

    writeLCD(16, 0, 0, "");
    writeLCD(16, 0, 1, "");

    delay(1000);
    is_started = true;
}

void loop() {
    if (digitalRead(RESET_PIN) == LOW) {
        if (wait(1000)) {
            hold_reset -= 1;
            if (hold_reset < 1) {
                hd.sisa_kredit_daya_dalam_detik_temp = 0;
                simpan_rekaman(hd, EEADDR);

                Serial.println("RESET BERHASIL");
                hold_reset = MAX_COUNTER;

                for(int i=0; i< 3; i++){
                  writeLCD(16, 0, 0, "");
                  writeLCD(16, 0, 1, "");
                  delay(500);
                  writeLCD(16, 0, 0, " RESET BERHASIL ");
                  buzzer_fflop(true);
                  delay(500);
                }
                buzzer_fflop(false);
                writeLCD(16, 0, 0, "");
                writeLCD(16, 0, 1, "");
            }
        }
    } else {
        hold_reset = MAX_COUNTER;
    }

    if (wait(1000)) {

//        Serial.print("Custom Address:");
//        Serial.println(pzem.readAddress(), HEX);

        if (is_ready == false) {
            writeLCD(16, 0, 0, "");
            writeLCD(16, 0, 1, "");
            writeLCD(16, 0, 0, "Sedang memuat...");
        }

        // Check if the data is valid
        if (isnan(voltage)) {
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
            // Read the data from the sensor
            voltage = pzem.voltage();
            current = pzem.current();
            power = pzem.power();
            energy = pzem.energy();
            frequency = pzem.frequency();
            pf = pzem.pf();

            if(is_ready == false){
                is_ready = true;
                writeLCD(16, 0, 0, "");
                writeLCD(16, 0, 1, "");
            }

            if(voltage > 0) {
              // debug power vars
              // show_power_vars(voltage, current, power, energy, frequency, pf);

              if(hd.sisa_kredit_daya_dalam_detik_temp > 0) {
                float estimasi_habis = 0;
                float beban_daya = 0;
                float powerA = hitung_beban_daya(voltage, current);
                float powerB = power;
                // ambil daya yang paling sesuai
                // daya dari perhitungan P = V*I atau P = SENSOR jika tidak watt terlalu kecil
                if (powerA > powerB)
                    beban_daya = powerA;
                else
                    beban_daya = powerB;

                if (hd.sisa_kredit_daya_dalam_detik_temp < 1 || isnan(hd.sisa_kredit_daya_dalam_detik_temp)) {
                    StoreData sd = konversi_uang_ke_sisa_daya(COIN, PERKWH);
                    estimasi_habis = hitung_estimasi_habis(sd.sisa_kredit_daya_dalam_detik, beban_daya);
                } else {
                    estimasi_habis = hitung_estimasi_habis(hd.sisa_kredit_daya_dalam_detik_temp, beban_daya);
                }

                if (beban_daya > hd.sisa_kredit_daya_dalam_detik_temp) {
                    digitalWrite(RELAY_PIN, LOW);
                    digitalWrite(RELAY_PIN_SUPPORT, LOW);
                    Serial.println("Switch status : OFF");
                    buzzer_fflop(true);
                } else {
                    digitalWrite(RELAY_PIN, HIGH);
                    if(current < 2)
                      digitalWrite(RELAY_PIN_SUPPORT, LOW);
                    else
                      digitalWrite(RELAY_PIN_SUPPORT, HIGH);
                    
                    hd.sisa_kredit_daya_dalam_detik_temp = hd.sisa_kredit_daya_dalam_detik_temp - beban_daya;
                    Serial.println("Switch status : ON");
                    buzzer_fflop(false);
                }

//                Serial.print("Estimasi habis : ");
//                Serial.println(estimasi_habis);
//                Serial.print("Saldo daya dalam detik : ");
//                Serial.print(hd.sisa_kredit_daya_dalam_detik_temp);
//                Serial.println(" Watt/Second");
//                Serial.print("Beban daya : ");
//                Serial.print(beban_daya);
//                Serial.println(" Watt");
                float sisa_daya_aktual = sisa_daya_ke_watt(hd.sisa_kredit_daya_dalam_detik_temp);
//                Serial.print("Sisa daya aktual : ");
//                Serial.print(sisa_daya_aktual);
//                Serial.println(" Watt");

                writeLCD(4, 0, 0, String(int(voltage)) + String("V"));
                writeLCD(5, 5, 0, String(current) + String("A"));
                writeLCD(5, 11, 0, String(int(power)) + String("W"));
                writeLCD(5, 0, 1, "SISA:");
                writeLCD(11, 5, 1, String(sisa_daya_aktual) + String("Wh"));
                hd.voltage = voltage;
                hd.current = current;
                hd.power = power;
                hd.energy = energy;
                hd.frequency = frequency;
                hd.pf = pf;
                simpan_rekaman(hd, EEADDR);
              } else {
                writeLCD(4, 0, 0, String(int(voltage)) + String("V"));
                writeLCD(5, 5, 0, String(current) + String("A"));
                writeLCD(5, 11, 0, String(int(power)) + String("W"));
                writeLCD(5, 0, 1, "SISA:");
                writeLCD(11, 5, 1, String("0Wh"));

                digitalWrite(RELAY_PIN, LOW);
                digitalWrite(RELAY_PIN_SUPPORT, LOW);
              }
            }
        }
    }
}

void intercept() {
    if(is_started == true) {
      Serial.println("Add coin");
      StoreData sd = konversi_uang_ke_sisa_daya(COIN, PERKWH);
      hd.sisa_kredit_daya_dalam_detik_temp += sd.sisa_kredit_daya_dalam_detik;
      simpan_rekaman(hd, EEADDR);
    }
}

void buzzer_fflop(bool set_on) {
    if (set_on == true) {
        if (is_buzzer == false) {
            digitalWrite(BUZZER_PIN, HIGH);
            is_buzzer = true;
        } else {
            digitalWrite(BUZZER_PIN, LOW);
            is_buzzer = false;
        }
    } else {
        digitalWrite(BUZZER_PIN, LOW);
    }
}
