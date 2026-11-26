from flask import Flask, render_template, Response
import serial
import threading
import queue
import json
import time

PORT = "COM9"          # change to your ESP32 port (e.g. /dev/ttyUSB0 on Linux)
BAUDRATE = 115200

app = Flask(__name__)

clients = []

# Global variable used to talk to the ESP32
esp32 = None


def read_esp32():
    global esp32

    try:
        esp32 = serial.Serial(PORT, BAUDRATE, timeout=1)
        time.sleep(3)

        print("✅ ESP32 connecté")

        while True:
            line = esp32.readline().decode("utf-8", errors="ignore").strip()

            if line.startswith("DEVICE;"):
                print("RECU :", line)

                parts = line.split(";")

                if len(parts) >= 4:
                    device = {
                        "name": parts[1],
                        "type": parts[2],
                        "rssi": int(parts[3])
                    }

                    for q in clients:
                        q.put(device)

            elif line:
                print("INFO ESP32 :", line)

    except Exception as e:
        print("❌ Erreur ESP32 :", e)


@app.route("/")
def index():
    return render_template("index.html")


@app.route("/events")
def events():
    q = queue.Queue()
    clients.append(q)

    def stream():
        try:
            while True:
                device = q.get()
                yield f"data: {json.dumps(device, ensure_ascii=False)}\n\n"
        except GeneratorExit:
            if q in clients:
                clients.remove(q)

    return Response(stream(), mimetype="text/event-stream")


@app.route("/start_scan")
def start_scan():
    global esp32

    if esp32:
        esp32.write(b"START\n")
        print("➡️ Commande envoyée ESP32 : START")
        return "START OK"

    return "ESP32 NON CONNECTE"


@app.route("/stop_scan")
def stop_scan():
    global esp32

    if esp32:
        esp32.write(b"STOP\n")
        print("➡️ Commande envoyée ESP32 : STOP")
        return "STOP OK"

    return "ESP32 NON CONNECTE"


if __name__ == "__main__":
    t = threading.Thread(target=read_esp32, daemon=True)
    t.start()

    app.run(
        host="0.0.0.0",
        port=5000,
        debug=False,
        threaded=True,
        use_reloader=False
    )
