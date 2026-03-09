#include <SoftwareSerial.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "LoRa_E220.h"

// --- KONFIGURASI PIN ---
#define LORA_RX D5 // Terhubung ke TXD LoRa
#define LORA_TX D6 // Terhubung ke RXD LoRa
#define LORA_AUX D7 // Pin AUX LoRa

// --- INISIALISASI OBJEK ---
SoftwareSerial mySerial(LORA_RX, LORA_TX);
// Inisialisasi LoRa hanya dengan Serial dan AUX (M0 & M1 sudah di-GND)
LoRa_E220 lora(&mySerial, LORA_AUX);

// Inisialisasi BME680 (I2C)
Adafruit_BME680 bme; 

// Inisialisasi OLED (Resolusi 128x64, I2C)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ID Node ini
String NODE_ID = "NODE1";

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- Memulai Transmitter NODE 1 ---");

  // Memulai SoftwareSerial untuk LoRa
  mySerial.begin(9600); 
  lora.begin();

  // Memulai I2C (Otomatis menggunakan D1 untuk SCL dan D2 untuk SDA pada NodeMCU)
  Wire.begin();

  // Memulai OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Alamat OLED biasanya 0x3C
    Serial.println(F("Gagal menemukan layar OLED"));
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0, 10);
    display.println("OLED OK");
    display.display();
  }

  // --- REVISI BME680: Ubah alamat ke 0x77 dan cegah WDT Reset ---
  if (!bme.begin(0x77)) { 
    Serial.println("Gagal menemukan sensor BME680! Cek kabel SDA dan SCL.");
    while (1) { 
      yield(); // Memberi tahu Watchdog Timer agar tidak me-restart NodeMCU
    } 
  }
  // -------------------------------------------------------------

  // Konfigurasi BME680 untuk pembacaan optimal
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150); // 320°C selama 150 md
}

void loop() {
  // Ambil data dari sensor
  if (!bme.performReading()) {
    Serial.println("Gagal membaca BME680");
    return;
  }

  float suhu = bme.temperature;
  float kelembaban = bme.humidity;
  float tekanan = bme.pressure / 100.0; // Konversi ke hPa
  float gas = bme.gas_resistance / 1000.0; // Konversi ke KOhms

  // Format Pesan: "NODE1,T:30.5,H:60.2,P:1012.5,G:45.2"
  String pesan = NODE_ID + ",T:" + String(suhu, 1) + 
                 ",H:" + String(kelembaban, 1) + 
                 ",P:" + String(tekanan, 1) + 
                 ",G:" + String(gas, 1);

  Serial.println("Mengirim data: " + pesan);

  // Kirim data via LoRa
  ResponseStatus rs = lora.sendMessage(pesan);
  if (rs.code == 1) {
    Serial.println("Pesan berhasil terkirim!");
  } else {
    Serial.println("Gagal mengirim pesan.");
  }

  // --- Tampilkan ke OLED (Versi Ringkas) ---
  display.clearDisplay();
  display.setCursor(0, 0);
  
  // Baris 1: ID Node
  display.setTextSize(1); 
  display.println("[" + NODE_ID + "]");
  
  // Baris 2-5: Data Sensor Singkat
  display.print("T : "); display.print(suhu, 1); display.println(" C");
  display.print("H : "); display.print(kelembaban, 1); display.println(" %");
  display.print("P : "); display.print(tekanan, 1); display.println(" hPa");
  display.print("G : "); display.print(gas, 1); display.println(" kO"); 
  
  display.display();
  // -----------------------------------------

  // Tunggu 5 detik sebelum mengirim data lagi
  delay(5000); 
}