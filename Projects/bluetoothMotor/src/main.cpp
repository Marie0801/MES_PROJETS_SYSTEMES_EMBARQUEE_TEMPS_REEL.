#include <Arduino.h>
#include <BluetoothSerial.h>
#include <DHT.h>

// Nom Bluetooth (modifiable)
#define BT_DEVICE_NAME "ESP32_TP1"

// Broches (adapter selon ton câblage)
const int LED_PIN = 27; // LED
const int LDR_PIN = 33; // LDR
const int VENTILATOR_PIN = 25; // Ventilateur (via transistor/MOSFET !)
const int DHT_PIN = 26; // DHT11

// Capteur DHT
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

// PWM
const int ledChannel = 0;
const int ventilatorChannel = 1;
const int freq = 500; // PWM à 500 Hz (adapté LED + ventilateur)
const int resolution = 8; // Valeurs 0-255

// Communication
BluetoothSerial SerialBT;
unsigned long lastReadTime = 0; // Timer capteurs

// États
bool ledState = false;
bool ventilatorState = false;

// Prototype
void readAndSendSensorData();

void setup() {
  Serial.begin(9600);
  SerialBT.begin(BT_DEVICE_NAME);
  Serial.println("✅ Bluetooth démarré. Attente de connexion...");

  // Broches sorties
  pinMode(LED_PIN, OUTPUT);
  pinMode(VENTILATOR_PIN, OUTPUT);

  // Configuration PWM
  ledcSetup(ledChannel, freq, resolution);
  ledcAttachPin(LED_PIN, ledChannel);

  ledcSetup(ventilatorChannel, freq, resolution);
  ledcAttachPin(VENTILATOR_PIN, ventilatorChannel);

  // Initialisation DHT
  dht.begin();
}

void readAndSendSensorData() {
  const unsigned long readInterval = 2000; // 2 sec
  if (millis() - lastReadTime >= readInterval) {
    lastReadTime = millis();

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();
    int ldrValue = analogRead(LDR_PIN);

    // Vérifie si les mesures DHT sont valides
    if (!isnan(humidity) && !isnan(temperature)) {
      String data = String(temperature) + "," + String(humidity) + "," + String(ldrValue);
      SerialBT.println(data);
      Serial.println("📡 Données envoyées : " + data);
    } else {
      Serial.println("⚠️ Erreur de lecture du DHT11");
    }
  }
}

void loop() {
  // Lecture et envoi périodique des capteurs
  readAndSendSensorData();

  // Commandes Bluetooth
  if (SerialBT.available()) {
    String receivedCmd = SerialBT.readStringUntil('\n');
    receivedCmd.trim(); // Nettoyage espaces

    if (receivedCmd.length() > 0) {
      Serial.print("➡️ Commande reçue : ");
      Serial.println(receivedCmd);
    }

    if (receivedCmd.startsWith("L")) {
      // Réglage luminosité LED
      int brightness = receivedCmd.substring(1).toInt();
      brightness = constrain(brightness, 0, 255);
      ledcWrite(ledChannel, brightness);
      Serial.println("💡 LED brightness = " + String(brightness));

    } else if (receivedCmd.startsWith("V")) {
      // Réglage vitesse ventilateur
      int speed = receivedCmd.substring(1).toInt();
      speed = constrain(speed, 0, 255);
      ledcWrite(ventilatorChannel, speed);
      Serial.println("🌀 Ventilateur speed = " + String(speed));

    } else if (receivedCmd == "C") {
      // Toggle LED (ON/OFF)
      ledState = !ledState;
      ledcWrite(ledChannel, ledState ? 255 : 0);
      SerialBT.println(ledState ? "LED ON" : "LED OFF");
      Serial.println(ledState ? "💡 LED ON" : "💡 LED OFF");

    } else if (receivedCmd == "A") {
      // Toggle ventilateur (ON/OFF)
      ventilatorState = !ventilatorState;
      ledcWrite(ventilatorChannel, ventilatorState ? 255 : 0);
      SerialBT.println(ventilatorState ? "Ventilateur ON" : "Ventilateur OFF");
      Serial.println(ventilatorState ? "🌀 Ventilateur ON" : "🌀 Ventilateur OFF");
    }
  }
}