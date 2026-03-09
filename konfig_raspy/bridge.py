import paho.mqtt.client as mqtt
from supabase import create_client, Client

# ==========================================
# 1. KONFIGURASI SUPABASE
# ==========================================
url: str = "https://XYZ.supabase.co" # GANTI DENGAN PROJECT URL SUPABASE ANDA
key: str = "eyJhb...GANTI_DENGAN_ANON_KEY_ANDA"
supabase: Client = create_client(url, key)

# ==========================================
# 2. KONFIGURASI MQTT
# ==========================================
MQTT_BROKER = "localhost" # Karena skrip ini jalan di Raspi yang sama dengan Mosquitto
MQTT_PORT = 1883
MQTT_TOPIC = "lora/sensors"

# ==========================================
# 3. FUNGSI PARSING & INSERT DATA
# ==========================================
def on_connect(client, userdata, flags, rc):
    print(f"Terhubung ke MQTT Broker dengan kode hasil: {rc}")
    client.subscribe(MQTT_TOPIC)
    print(f"Mendengarkan topik: {MQTT_TOPIC}")

def on_message(client, userdata, msg):
    payload = msg.payload.decode("utf-8")
    print(f"\n[MQTT MASUK] Data diterima: {payload}")
    
    # Format dari NodeMCU: NODE1,T:30.5,H:60.2,P:1012.5,G:45.2
    try:
        parts = payload.split(',')
        node_id = parts[0]
        
        # Mengekstrak angka dari string
        suhu = float(parts[1].split(':')[1])
        kelembaban = float(parts[2].split(':')[1])
        tekanan = float(parts[3].split(':')[1])
        gas = float(parts[4].split(':')[1])
        
        # Menyiapkan data JSON untuk Supabase
        data_insert = {
            "node_id": node_id,
            "temperature": suhu,
            "humidity": kelembaban,
            "pressure": tekanan,
            "gas": gas
        }
        
        # Mengirim ke Supabase
        print("Meneruskan ke Supabase...")
        response = supabase.table("sensor_data").insert(data_insert).execute()
        print("Sukses tersimpan ke database!")

    except Exception as e:
        print(f"Gagal memproses/menyimpan data. Error: {e}")

# ==========================================
# 4. MENJALANKAN PROGRAM
# ==========================================
client = mqtt.Client()
client.on_connect = on_connect
client.on_message = on_message

client.connect(MQTT_BROKER, MQTT_PORT, 60)

print("Memulai service jembatan IoT...")
client.loop_forever() # Program akan terus berjalan mendengarkan pesan