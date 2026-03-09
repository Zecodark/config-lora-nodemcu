#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <SoftwareSerial.h>
#include "LoRa_E220.h"

// ==========================================
// 1. PENGATURAN WI-FI & MQTT (SILAKAN UBAH)
// ==========================================
const char* ssid = "zecodark";         // <-- UBAH: Nama Wi-Fi Anda
const char* password = "1234Abcde"; // <-- UBAH: Password Wi-Fi Anda

const char* mqtt_server = "10.108.4.171";    // <-- UBAH: IP Address Raspberry Pi Anda
const int mqtt_port = 1883;                  // Port standar MQTT Mosquitto
const char* mqtt_topic = "lora/sensors";     // Topik tempat data dikirim

// ==========================================
// 2. KONFIGURASI PIN LORA
// ==========================================
#define LORA_RX D5  // Terhubung ke TXD LoRa
#define LORA_TX D6  // Terhubung ke RXD LoRa
#define LORA_AUX D1 // Pin AUX LoRa
// (M0 dan M1 biarkan tetap terhubung ke GND)

SoftwareSerial mySerial(LORA_RX, LORA_TX);
LoRa_E220 lora(&mySerial, LORA_AUX);

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Menghubungkan ke Wi-Fi: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi Terhubung!");
  Serial.print("IP Address Gateway: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Mencoba koneksi MQTT ke Raspberry Pi... ");
    String clientId = "ESP8266Gateway-";
    clientId += String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str())) {
      Serial.println("Berhasil Terhubung ke Server!");
    } else {
      Serial.print("Gagal, rc=");
      Serial.print(client.state());
      Serial.println(" coba lagi dalam 5 detik");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- Memulai GATEWAY (LoRa to MQTT) ---");

  // Memulai LoRa
  mySerial.begin(9600); 
  lora.begin();
  
  // Memulai Wi-Fi & MQTT
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  
  Serial.println("Gateway siap mendengarkan pesan LoRa dan meneruskan ke Server...");
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop(); 

  // Mengecek apakah ada data LoRa yang masuk
  if (lora.available() > 1) {
    ResponseContainer rc = lora.receiveMessage();

    if (rc.status.code == 1) {
      String dataMasuk = rc.data;
      Serial.println("\n[LORA IN] Pesan masuk: " + dataMasuk);

      Serial.print("[MQTT OUT] Meneruskan ke topik '");
      Serial.print(mqtt_topic);
      Serial.println("'...");
      
      // Mengirim data ke Raspberry Pi
      if(client.publish(mqtt_topic, dataMasuk.c_str())) {
         Serial.println("-> STATUS: Sukses terkirim ke Server!");
      } else {
         Serial.println("-> STATUS: Gagal mengirim ke Server.");
      }
    }
  }
}