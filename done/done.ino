#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64 
#define OLED_RESET     -1 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define SENSOR_PIN A1 
#define DRY_THRESHOLD 520
#define WET_THRESHOLD 300

int soilmoisturepercent = 0;

void setup() {
  Serial.begin(9600);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED gagal diinisialisasi");
    for(;;);
  }
  
  display.clearDisplay();
  display.display();
}

void loop() {
  int sensorValue = analogRead(SENSOR_PIN);
  
  // Hitung persentase
  soilmoisturepercent = map(sensorValue, DRY_THRESHOLD, WET_THRESHOLD, 0, 100);
  soilmoisturepercent = constrain(soilmoisturepercent, 0, 100);

  display.clearDisplay();

  // --- BAGIAN HEADER ---
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("SOIL STATUS:");
  
  // Logika Status Kanan Atas
  display.setCursor(75, 0);
  if(soilmoisturepercent > 70) {
    display.print("BASAH");
  } else if (soilmoisturepercent > 30) {
    display.print("OK");
  } else {
    display.print("KERING");
  }
  
  display.drawFastHLine(0, 10, 128, SSD1306_WHITE); // Garis pemisah horizontal

  // --- BAGIAN NILAI PERSEN (TENGAH) ---
  display.setTextSize(3);
  display.setCursor(20, 20);
  if(soilmoisturepercent < 100) display.print(" "); // Penyeimbang posisi jika < 100
  display.print(soilmoisturepercent);
  display.print("%");

  // --- BAGIAN RAW DATA (BAWAH KIRI) ---
  display.setTextSize(1);
  display.setCursor(0, 50);
  display.print("Raw: ");
  display.print(sensorValue);

  // --- PROGRESS BAR (BAWAH KANAN) ---
  // Membuat kotak indikator visual di pojok kanan bawah
  display.drawRect(70, 52, 55, 10, SSD1306_WHITE); // Garis luar bar
  int barWidth = map(soilmoisturepercent, 0, 100, 0, 51);
  display.fillRect(72, 54, barWidth, 6, SSD1306_WHITE); // Isi bar sesuai persen

  display.display(); 
  delay(1000);
}