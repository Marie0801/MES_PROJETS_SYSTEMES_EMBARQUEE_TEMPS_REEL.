#include <Arduino.h>
#include <BluetoothSerial.h>  // Inclusion de la bibliothèque pour la communication Bluetooth

BluetoothSerial SerialBT;     // Création d'un objet pour gérer la communication Bluetooth

const int LEDpin = 27;        // Broche utilisée pour la LED
const int LDRpin = 33;        // Broche utilisée pour le capteur de lumière LDR

int bright = 0;               // Variable pour la luminosité de la LED
int LDR = 0;                  // Valeur lue du capteur LDR
int LEDstate = 0;             // État de la LED (0 = éteinte, 1 = allumée)
int channel = 0;              // Canal utilisé pour la sortie PWM

String str = "";              // Chaîne pour stocker les données reçues
unsigned long lastTime = 0;   // Dernier instant d'envoi des données

void setup() {
  Serial.begin(115200);                             // Initialisation de la communication série à 9600 bauds
  SerialBT.begin("ESP32_Bluetooth_Marie");              // Démarrage du module Bluetooth avec le nom ESP32_Bluetooth

  pinMode(LEDpin, OUTPUT);                        // Définition de la broche LED en sortie
  ledcSetup(channel, 1000, 8); 
  ledcAttachPin(LEDpin, channel);                 // Attache la LED au canal PWM choisi
                     // Configure le canal PWM (fréquence = 1 kHz, résolution = 8 bits)
  ledcWrite(channel, LEDstate);                   // État initial de la LED (éteinte)
}

void loop() {
  char c;                                         // Variable temporaire pour stocker les caractères reçus
  str = "";                                       // Réinitialisation de la chaîne reçue
 digitalWrite(LEDpin, HIGH);
 delay(1000);
 digitalWrite(LEDpin, LOW);
 delay(1000);
  // Lecture des données Bluetooth
  while (SerialBT.available() > 0) {
    c = SerialBT.read();                          // Lecture d'un caractère
    str += c;                                     // Ajout du caractère à la chaîne
  }

  // Traitement de la commande reçue
  if (str == "C") {
    LEDstate = 1 - LEDstate;                      // Inversion de l'état de la LED
    SerialBT.print(LEDstate ? "H" : "L");         // Envoi "H" si LED allumée, "L" si éteinte
    ledcWrite(channel, LEDstate * 255);           // Allumer ou éteindre la LED (255 = pleine puissance)
    delay(20);                                    // Pause pour stabilité
  } 
  else if (LEDstate == 1) {
    bright = str.toInt();                         // Conversion de la chaîne en entier (luminosité)
    ledcWrite(channel, bright);                   // Réglage de la luminosité via PWM
  }

  // Envoi de la valeur du capteur LDR toutes les 2 secondes
  if (millis() - lastTime > 2000) {
    lastTime = millis();                          // Mise à jour du temps
    LDR = analogRead(LDRpin);                     // Lecture de la valeur du capteur de lumière
    SerialBT.println(LDR);                        // Envoi de la valeur via Bluetooth
  }
}
