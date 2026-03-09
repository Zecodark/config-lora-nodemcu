# 🍓 Panduan Setup Raspberry Pi: MQTT Broker & Python Environment

Dokumen ini berisi langkah-langkah untuk mengatur Raspberry Pi sebagai *server* lokal (MQTT Broker) dan menyiapkan *environment* Python untuk meneruskan data sensor dari jaringan LoRa ke database Supabase.

---

## 1. Instalasi & Aktivasi Mosquitto
Langkah pertama adalah memperbarui sistem dan menginstal Mosquitto (MQTT Broker) beserta alat klien bawaannya.

Buka terminal Raspberry Pi dan jalankan perintah berikut secara berurutan:

```bash
# Memperbarui daftar paket bawaan Linux
sudo apt update

# Menginstal Mosquitto broker dan klien pendukungnya
sudo apt install mosquitto mosquitto-clients -y

# Mengatur agar Mosquitto otomatis berjalan saat Raspberry Pi dihidupkan
sudo systemctl enable mosquitto

# Menjalankan service Mosquitto saat ini juga
sudo systemctl start mosquitto