# ⚡ Panduan Setup Database Cloud (Supabase)

Dokumen ini berisi langkah-langkah untuk menyiapkan Supabase sebagai *database cloud real-time* yang akan menerima, menyimpan, dan menyajikan data sensor dari peladen lokal (Raspberry Pi) menggunakan metode REST API.

---

## 1. Membuat Proyek Baru
1. Buka situs [Supabase](https://supabase.com/) dan lakukan *Login* atau pendaftaran akun.
2. Di halaman *Dashboard*, klik tombol **"New Project"**.
3. Pilih *Organization* Anda, lalu isi detail proyek:
   * **Name:** IoT LoRa Dashboard (atau sesuai keinginan)
   * **Database Password:** Buat *password* yang kuat (simpan baik-baik).
   * **Region:** Pilih *server* terdekat (misal: *Singapore*) agar latensi lebih rendah.
4. Klik **"Create new project"** dan tunggu beberapa menit hingga *database* selesai disiapkan.

---

## 2. Membuat Tabel Penyimpanan Data
Setelah proyek aktif, kita perlu membuat "wadah" untuk menampung data dari sensor BME680.

1. Pada menu navigasi sebelah kiri, klik ikon **Table Editor** (ikon berbentuk *spreadsheet*).
2. Klik tombol **"Create a new table"**.
3. Isi konfigurasi tabel berikut:
   * **Name:** `sensor_data`
   * **Enable Row Level Security (RLS):** Centang/Biarkan menyala (Kita akan mem- *bypass* ini menggunakan *Secret Key* dari *backend*).
   * **Enable Realtime:** Centang opsi ini agar data bisa langsung dikirim ke aplikasi UI/Flutter secara *live*.
4. Tambahkan kolom-kolom (*Columns*) berikut di bawah kolom bawaan (`id` dan `created_at`):
   * `node_id` (Tipe: `text` atau `varchar`)
   * `temperature` (Tipe: `float4` atau `float8`)
   * `humidity` (Tipe: `float4` atau `float8`)
   * `pressure` (Tipe: `float4` atau `float8`)
   * `gas` (Tipe: `float4` atau `float8`)
5. Klik **"Save"** untuk membuat tabel.

---

## 3. Mengambil URL dan Kunci API (Credentials)
Agar skrip Python di Raspberry Pi bisa mengirim data ke tabel tersebut, kita membutuhkan URL dan Kunci Akses Khusus.

1. Pergi ke menu **Settings** (ikon roda gigi di kiri bawah).
2. Pilih menu **API**.
3. Temukan dan salin dua parameter penting berikut:
   * **Project URL:** Alamat *server* proyek (contoh: `https://[KODE-UNIK].supabase.co`).
   * **Project API Keys (Secret):** Pada bagian *Secret keys*, salin kunci yang memiliki nama `default` (biasanya diawali dengan `sb_secret_...`). 
   *(Catatan: Kunci 'secret' ini memberikan hak akses VIP/Backend, sehingga data dari Raspberry Pi dipastikan pasti masuk tanpa tertahan oleh sistem keamanan RLS).*

---

## 4. Integrasi ke Skrip Backend (Raspberry Pi)
Masukkan URL dan API Key yang didapat dari Langkah 3 ke dalam file `bridge.py` di Raspberry Pi.

```python
# Ganti KODE-UNIK dengan URL proyek Anda dan tambahkan /rest/v1/nama_tabel
SUPABASE_URL = "https://[KODE-UNIK].supabase.co/rest/v1/sensor_data" 

# Masukkan Secret Key Anda
SUPABASE_KEY = "sb_secret_xxxxxxxxxxxxxxxxxxxxxxxx"