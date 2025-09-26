#include <TM1637Display.h>

// Pin Lampu TL1
const int r1 = 2;
const int y1 = 3;
const int g1 = 4;

// Pin Lampu TL2
const int r2 = 7;
const int y2 = 8;
const int g2 = 9;

// Pin Lampu TL3
const int r3 = 22;
const int y3 = 24;
const int g3 = 26;

// 7 Segment TL1
#define CLK1 6
#define DIO1 5
TM1637Display display1(CLK1, DIO1);

// 7 Segment TL2
#define CLK2 10
#define DIO2 11
TM1637Display display2(CLK2, DIO2);

// 7 Segment TL3
#define CLK3 28
#define DIO3 30
TM1637Display display3(CLK3, DIO3);

// Waktu countdown untuk semua (total fase 10 detik, hijau ~8 detik + kuning 2 detik)
int timer = 10;

// Kondisi fase: 1=TL1 aktif (hijau/kuning), 2=TL2 aktif, 3=TL3 aktif
int kondisi = 1;

void setup() {
  // Inisialisasi pin output
  pinMode(r1, OUTPUT); pinMode(y1, OUTPUT); pinMode(g1, OUTPUT);
  pinMode(r2, OUTPUT); pinMode(y2, OUTPUT); pinMode(g2, OUTPUT);
  pinMode(r3, OUTPUT); pinMode(y3, OUTPUT); pinMode(g3, OUTPUT);

  // Inisialisasi display
  display1.setBrightness(0x0f); display2.setBrightness(0x0f); display3.setBrightness(0x0f);
  display1.clear(); display2.clear(); display3.clear();
  
  // Mulai dengan kondisi 1: Semua display 10, TL1 mulai hijau
  delay(1000);  // Stabilisasi awal
}

void loop() {
  // Tampilkan waktu countdown yang sama ke semua display (berjalan bersamaan)
  display1.showNumberDec(timer, false);
  display2.showNumberDec(timer, false);
  display3.showNumberDec(timer, false);

  // Handle lampu berdasarkan kondisi (hanya 1 TL aktif per fase, lainnya merah)
  switch (kondisi) {
    case 1: // TL1 aktif (hijau/kuning), TL2 & TL3 merah
      setLampu(timer, r1, y1, g1);  // TL1: hijau >2, kuning <=2
      setLampuMerah(r2, y2, g2);    // TL2: merah, display countdown 10 detik
      setLampuMerah(r3, y3, g3);    // TL3: merah, display countdown 10 detik
      break;

    case 2: // TL2 aktif, TL1 & TL3 merah
      setLampuMerah(r1, y1, g1);    // TL1: merah
      setLampu(timer, r2, y2, g2);  // TL2: hijau >2, kuning <=2
      setLampuMerah(r3, y3, g3);    // TL3: merah
      break;

    case 3: // TL3 aktif, TL1 & TL2 merah
      setLampuMerah(r1, y1, g1);    // TL1: merah
      setLampuMerah(r2, y2, g2);    // TL2: merah
      setLampu(timer, r3, y3, g3);  // TL3: hijau >2, kuning <=2
      break;
  }

  // Delay 1 detik
  delay(1000);
  timer--;

  // Ganti fase jika timer habis (setelah kuning selesai)
  if (timer < 0) {
    timer = 10;  // Reset countdown untuk fase baru (semua display mulai dari 10 lagi)
    kondisi++;
    if (kondisi > 3) kondisi = 1;
    
    // Clear display sebentar untuk transisi visual (opsional)
    display1.clear(); display2.clear(); display3.clear();
    delay(200);  // Jeda singkat antar fase (hindari flicker)
  }
}

// Fungsi logika lampu untuk TL aktif (hijau saat >2, kuning saat <=2)
void setLampu(int waktu, int r, int y, int g) {
  if (waktu > 2) {
    // Hijau: mulai fase (waktu 10-3, ~8 detik)
    digitalWrite(r, LOW);
    digitalWrite(y, LOW);
    digitalWrite(g, HIGH);
  } else if (waktu > 0) {
    // Kuning: switching dimulai saat hitungan 2 detik (waktu 2-1, 2 detik warning)
    digitalWrite(r, LOW);
    digitalWrite(y, HIGH);
    digitalWrite(g, LOW);
  } else {
    // Jika timer 0, paksa merah (meski fase akan ganti segera)
    digitalWrite(r, HIGH);
    digitalWrite(y, LOW);
    digitalWrite(g, LOW);
  }
}

// Fungsi untuk memaksa lampu jadi merah (untuk TL tidak aktif)
void setLampuMerah(int r, int y, int g) {
  digitalWrite(r, HIGH);
  digitalWrite(y, LOW);
  digitalWrite(g, LOW);
}
