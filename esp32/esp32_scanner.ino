#include <WiFi.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>

#define RED_PIN    25
#define GREEN_PIN  26
#define BLUE_PIN   27
#define BUZZER_PIN 13

BLEScan* pBLEScan;

// Etat du scan
bool scanActive = false;

// Nettoyer les noms avant envoi Python
String cleanText(String txt) {
  txt.replace("\n", "");
  txt.replace("\r", "");
  txt.replace(";", "_");
  txt.trim();
  return txt;
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("ESP32 PRET");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  BLEDevice::init("");
  pBLEScan = BLEDevice::getScan();
  pBLEScan->setActiveScan(true);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  ledOff();
  digitalWrite(BUZZER_PIN, LOW);
}

void loop() {

  // Lire commandes Python
  if (Serial.available()) {

    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "START") {
      scanActive = true;
      Serial.println("SCAN START");
    }

    if (cmd == "STOP") {
      scanActive = false;

      // Eteindre LED RGB et buzzer
      ledOff();
      digitalWrite(BUZZER_PIN, LOW);

      Serial.println("SCAN STOP");
    }
  }

  // Si systeme arrete
  if (!scanActive) {
    delay(200);
    return;
  }

  Serial.println();
  Serial.println("Nouvelle detection chaque 5 secondes");
  Serial.println("==================================");

  int totalWifi = WiFi.scanNetworks();

  if (totalWifi == 0) {
    Serial.println("Aucun reseau WiFi detecte");
  } else {
    Serial.println("----- WiFi detecte -----");

    for (int i = 0; i < totalWifi; i++) {
      String wifiName = cleanText(WiFi.SSID(i));
      int wifiRSSI = WiFi.RSSI(i);

      Serial.print("  >> ");
      Serial.print(wifiName);
      Serial.print(" | RSSI: ");
      Serial.print(wifiRSSI);
      Serial.println(" dBm");

      String wifiID = WiFi.BSSIDstr(i);
      Serial.println("DEVICE;" + wifiName + ";WIFI;" + String(wifiRSSI) + ";" + wifiID);

      delay(10);
    }
  }

  Serial.println();

  BLEScanResults results = pBLEScan->start(5, false);
  int totalBluetooth = results.getCount();

  if (totalBluetooth == 0) {
    Serial.println("Aucun Bluetooth detecte");
  } else {
    Serial.println("----- BLT detecte -----");

    for (int i = 0; i < totalBluetooth; i++) {
      BLEAdvertisedDevice device = results.getDevice(i);

      // Utiliser directement l'adresse MAC Bluetooth
      String btName = device.getAddress().toString().c_str();
      int btRSSI = device.getRSSI();

      Serial.print("  >> Nom: ");
      Serial.print(btName);
      Serial.print(" | MAC: ");
      Serial.print(device.getAddress().toString().c_str());
      Serial.print(" | RSSI: ");
      Serial.print(btRSSI);
      Serial.println(" dBm");

      Serial.println("DEVICE;" + btName + ";BT;" + String(btRSSI));

      delay(10);
    }
  }

  Serial.println();
  Serial.println("----- RESULTAT FINAL -----");
  Serial.print("Total WiFi : ");
  Serial.println(totalWifi);
  Serial.print("Total Bluetooth : ");
  Serial.println(totalBluetooth);

  if (totalWifi > 0 && totalBluetooth > 0) {
    Serial.println("ETAT : WIFI + BLUETOOTH");
    ledRouge();
    troisBips();
  }
  else if (totalWifi > 0 && totalBluetooth == 0) {
    Serial.println("ETAT : WIFI SEULEMENT");
    ledVerte();
    deuxBips();
  }
  else if (totalWifi == 0 && totalBluetooth > 0) {
    Serial.println("ETAT : BLUETOOTH SEULEMENT");
    ledBleue();
    unBip();
  }
  else {
    Serial.println("ETAT : AUCUN");
    ledOff();
  }

  pBLEScan->clearResults();

  Serial.println("==================================");

  delay(5000);
}

// LED RGB ANODE COMMUNE (LOW = allume)
void ledRouge() {
  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, HIGH);
  digitalWrite(BLUE_PIN, HIGH);
}

void ledVerte() {
  digitalWrite(RED_PIN, HIGH);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, HIGH);
}

void ledBleue() {
  digitalWrite(RED_PIN, HIGH);
  digitalWrite(GREEN_PIN, HIGH);
  digitalWrite(BLUE_PIN, LOW);
}

void ledOff() {
  digitalWrite(RED_PIN, HIGH);
  digitalWrite(GREEN_PIN, HIGH);
  digitalWrite(BLUE_PIN, HIGH);
}

// BUZZER
void unBip() {
  bip();
}

void deuxBips() {
  bip();
  delay(300);
  bip();
}

void troisBips() {
  bip();
  delay(300);
  bip();
  delay(300);
  bip();
}

void bip() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);
  delay(200);
}
