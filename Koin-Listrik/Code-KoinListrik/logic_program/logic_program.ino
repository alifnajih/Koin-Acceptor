StoreData konversi_uang_ke_sisa_daya(long uang, float harga_per_kwh) {
  StoreData obj;
  obj.harga_1_watt = harga_per_kwh / uang;
  obj.dapatkan_kredit_watt = uang / obj.harga_1_watt;
  obj.sisa_kredit_daya_dalam_detik = obj.dapatkan_kredit_watt * 3600; 
  obj.harga_perkwh = harga_per_kwh;
  obj.uang = uang;
  return obj;
}

float sisa_daya_ke_watt(float sisa_daya){
  return sisa_daya / 3600;
}

float hitung_beban_daya(float voltage, float current){ 
  return voltage * current;
}

float hitung_estimasi_habis(float sisa_kredit_daya_dalam_detik, float beban_daya){
  if(beban_daya < 1)
    return 0;
  else 
    return (sisa_kredit_daya_dalam_detik / beban_daya)/3600;
}

void show_vars(StoreData *p) {
  Serial.print("Uang dari koin acceptor : Rp.");Serial.println(p->uang);
  Serial.print("Harga per-Kwh : Rp.");Serial.println(p->harga_perkwh);
  Serial.print("Harga 1 watt per-Rupiah : Rp.");Serial.println(p->harga_1_watt);
  Serial.print("Mendapatkan Watt : ");Serial.print(p->dapatkan_kredit_watt);Serial.println(" watt/seconds");
  Serial.print("Total kredit daya dalam detik selama 1 jam : "); Serial.print(p->sisa_kredit_daya_dalam_detik);Serial.println(" watt/seconds");
  Serial.print("Sisa dalam watt : ");Serial.print(sisa_daya_ke_watt(p->sisa_kredit_daya_dalam_detik));Serial.println(" watt");
}

bool wait(unsigned long duration)
{
  static unsigned long startTime;
  static bool isStarted = false;

  if(isStarted == false)
  {
    startTime = millis();
    isStarted = true;
    return false;
  }

  if(millis() - startTime >= duration)
  {
    isStarted = false;
    return true;
  }
  return false;
}

void writeLCDLine(int col, int row, String text) {
  lcd.setCursor(col,row);
  lcd.print(text);
}

void clearLCDLine(int row, int total_cols){
 for(int n = 0; n < total_cols; n++) {
   lcd.setCursor(n,row);
   lcd.print(" ");
 }
 lcd.setCursor(0,row); // set cursor in the beginning of deleted line
}

void reverse(char *x, int begin, int end)
{
  char c;
  if (begin >= end)
    return;
  c = *(x + begin);
  *(x + begin) = *(x + end);
  *(x + end)   = c;

  reverse(x, ++begin, --end);
}

String rupiah(long a) {
  String ans;
  String n = String(a);
  int count = 0;
  char buff[12];

  for (int i = n.length() - 1; i >= 0; i--) {
    ans += n[i];
    count++;
    if (count == 3) {
      ans += ('.');
      count = 0;
    }
  }
  if (ans.length() % 4 == 0){
    ans.remove(ans.length()-1, 1);
  }
  ans.toCharArray(buff, 12);
  reverse (buff, 0, ans.length() - 1);
 
  return String(buff);
}

void simpan_rekaman(HistoryData hd, int eeaddr){
  EEPROM.put(eeaddr,hd);
}

HistoryData dapatkan_rekaman(int eeaddr) {
  HistoryData hd;
  EEPROM.get(eeaddr,hd);
  return hd;
}

void show_power_vars(float voltage, float current, float power, float energy, float frequency, float pf) {
  /*
  Serial.print("Voltage: ");      Serial.print(voltage);      Serial.println("V");
  Serial.print("Current: ");      Serial.print(current);      Serial.println("A");
  Serial.print("Power: ");        Serial.print(power);        Serial.println("W");
  Serial.print("Energy: ");       Serial.print(energy,3);     Serial.println("kWh");
  Serial.print("Frequency: ");    Serial.print(frequency, 1); Serial.println("Hz");
  Serial.print("PF: ");           Serial.println(pf);
  */
}

void initMyLCD() {
  lcd.init();
  lcd.backlight();
  lcd.clear();  
}

void writeLCD(int max_char, int cols, int rows, String message){
  lcd.setCursor(cols,rows);
  if(message.length() > max_char){
    for(int i = 0; i < max_char; i++){
      message.concat(" ");
    }
    lcd.print("ERR");
  } else {
    int total_space = max_char - message.length();
    if(total_space > 0) {
      for(int i = 0; i < total_space; i++){
        message.concat(" ");
      }
      lcd.print(message);
    } else {
      lcd.print(message);
    }
  }
}

