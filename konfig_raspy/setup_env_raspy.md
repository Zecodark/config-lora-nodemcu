# Membuat virtual environment bernama 'myenv'
python3 -m venv myenv

# Mengaktifkan virtual environment
source myenv/bin/activate

# Menginstal library yang dibutuhkan (MQTT Client dan Supabase SDK/REST)
pip install paho-mqtt supabase