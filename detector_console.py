"""Console mode: read the ESP32 serial output and flag strong-signal devices.

Run this OR the Flask server (server/app.py), not both at the same time:
only one program can open the serial port.
"""
import serial
import time

PORT = "COM9"          # change to your ESP32 port
BAUDRATE = 115200
SUSPECT_RSSI = -55     # dBm: stronger than this = device very close

esp32 = serial.Serial(PORT, BAUDRATE, timeout=1)
time.sleep(3)

# Tell the ESP32 to start scanning
esp32.write(b"START\n")

print("✅ ESP32 connecté sur", PORT)
print("📡 Détection en cours...\n")

while True:
    try:
        line = esp32.readline().decode("utf-8", errors="ignore").strip()

        if line.startswith("DEVICE;"):
            parts = line.split(";")

            # WiFi lines have 5 fields (with BSSID), Bluetooth lines have 4
            if len(parts) >= 4:
                name = parts[1]
                device_type = parts[2]
                rssi = int(parts[3])

                print("--------- APPAREIL DETECTE ---------")
                print("Nom  :", name)
                print("Type :", device_type)
                print("RSSI :", rssi, "dBm")

                if rssi > SUSPECT_RSSI:
                    print("Statut : SUSPECT 🚨")
                else:
                    print("Statut : OK ✅")

                print("------------------------------------\n")

    except KeyboardInterrupt:
        print("\nArrêt du programme.")
        esp32.write(b"STOP\n")
        esp32.close()
        break
