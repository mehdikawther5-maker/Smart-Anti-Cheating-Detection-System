# Smart Anti-Cheating Detection System

An ESP32-based system that scans nearby WiFi networks and Bluetooth devices
to help detect suspicious electronic devices during exams. Results are shown
in real time on a Flask web dashboard.

## Features
- ESP32 scans WiFi (SSID, RSSI, BSSID) and Bluetooth (MAC, RSSI) every 5 seconds
- Hardware alerts (common-anode RGB LED + buzzer):
  - WiFi + Bluetooth: red LED, 3 beeps
  - WiFi only: green LED, 2 beeps
  - Bluetooth only: blue LED, 1 beep
- Real-time web dashboard (Flask + Server-Sent Events)
  - Exam configuration (room, module, start time, duration)
  - Countdown timer with automatic CSV export at the end of the exam
  - Signal-strength indicator and suspect flagging (RSSI > -55 dBm)
  - Event log, dark/light mode, manual CSV export
- Console mode (`detector_console.py`) for quick tests without the web interface

## Hardware
- ESP32
- Common-anode RGB LED (pins 25, 26, 27)
- Buzzer (pin 13)

## Tech stack
ESP32 (Arduino C++), Python, Flask, pySerial, HTML / CSS / JavaScript

## Project structure
```
esp32/esp32_scanner.ino       ESP32 firmware
server/app.py                 Flask server (serial <-> web)
server/templates/index.html   Dashboard
detector_console.py           Console mode
requirements.txt
```

## How to run
1. Open `esp32/esp32_scanner.ino` in the Arduino IDE and upload it to the ESP32.
2. Install the dependencies:
   ```bash
   pip install -r requirements.txt
   ```
3. In `server/app.py`, set `PORT` to your ESP32 port (for example `COM9`).
4. Start the server:
   ```bash
   python server/app.py
   ```
5. Open http://localhost:5000, fill in the exam information and click **Activer le système**.

## Screenshots
Add your screenshots to an `images/` folder and link them here:
`![dashboard](images/dashboard.png)`

## Note
Educational project. Use it only with proper authorization, since it
scans identifiers of nearby devices.
