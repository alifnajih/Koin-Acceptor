typedef struct {
  float harga_1_watt;
  float dapatkan_kredit_watt;
  float sisa_kredit_daya_dalam_detik;
  float harga_perkwh;
  long uang;
} StoreData;

typedef struct {
  float voltage;
  float current;
  float power;
  float energy;
  float frequency;
  float pf;
  float sisa_kredit_daya_dalam_detik_temp;
} HistoryData;

HistoryData dapatkan_rekaman(int eeaddr);
StoreData konversi_uang_ke_sisa_daya(long uang=0, float harga_per_kwh=1444.70);

void simpan_rekaman(HistoryData hd, int eeaddr);
float hitung_beban_daya(float voltage, float current);
float hitung_estimasi_habis(float sisa_kredit_daya_dalam_detik, float beban_daya);
float sisa_daya_ke_watt(float sisa_daya);
void show_vars(StoreData *p);
void show_power_vars(float voltage, float current, float power, float energy, float frequency, float pf);
float estimasi_habis(float sisa_kredit_daya_dalam_detik, float beban_daya);
bool wait(unsigned long duration);
void writeLCDLine(int col, int row, String text);
void clearLCDLine(int row, int total_cols);
void reverse(char *x, int begin, int end);
String rupiah(long a);
void writeLCD(int max_char, int cols, int rows, String message);
void initMyLCD();
