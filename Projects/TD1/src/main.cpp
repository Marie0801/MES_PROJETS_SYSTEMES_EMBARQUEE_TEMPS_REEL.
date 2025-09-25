#include <Arduino.h>
#include <IRremote.h>
#include <ESP32Servo.h>  // ✅ Bibliothèque compatible ESP32

/*-----( Constantes et variables )-----*/
const int RECV_PIN = 15;   // Broche du récepteur IR
const int LED_PIN = 23;    // Broche de la LED

int ledLevel = 128;        // Luminosité initiale
bool ledState = false;     // État initial de la LED

// Servo moteur
const int SERVO_PIN = 27;
Servo myServo;
int servoPos = 90;         // Position initiale du servo
String doorState = "Fermée"; // état porte

// Paramètres PWM
const int pwmChannel = 0;
const int pwmFreq = 5000;
const int pwmResolution = 8;

// 🔹 Prototype de la fonction
void translateIR(uint32_t command);

/*-----( Setup )-----*/
void setup() {
  Serial.begin(9600);
  Serial.println("Contrôle LED + Servo avec télécommande IR ESP32");

  // IR receiver
  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);

  // LED PWM
  ledcSetup(pwmChannel, pwmFreq, pwmResolution);
  ledcAttachPin(LED_PIN, pwmChannel);

  // Servo
  myServo.attach(SERVO_PIN);
  myServo.write(servoPos); // position neutre
}

/*-----( Loop )-----*/
void loop() {
  if (IrReceiver.decode()) {
    uint32_t code = IrReceiver.decodedIRData.decodedRawData; 
    uint32_t command = IrReceiver.decodedIRData.command;     // ✅ juste la commande (8 bits)

    // Affichage debug
    Serial.print("Code brut reçu : 0x");
    Serial.println(code, HEX);
    Serial.print("Commande (8 bits) : 0x");
    Serial.println(command, HEX);

    translateIR(command);
    IrReceiver.resume();
  }
}

/*-----( Fonction de traitement IR )-----*/
void translateIR(uint32_t command) {
  switch (command) {
    case 0xA2: // POWER : ON/OFF LED
      ledState = !ledState;
      if (ledState) {
        ledcWrite(pwmChannel, ledLevel);
        Serial.print("💡 LED ON | Luminosité = ");
        Serial.println(ledLevel);
      } else {
        ledcWrite(pwmChannel, 0);
        Serial.println("💡 LED OFF");
      }
      break;

    case 0x98: // VOL- : diminuer luminosité
      if (ledState && ledLevel > 25) {
        ledLevel -= 25;
        ledcWrite(pwmChannel, ledLevel);
        Serial.print("💡 Luminosité diminuée : ");
        Serial.println(ledLevel);
      }
      break;

    case 0x2: // VOL+ : augmenter luminosité
      if (ledState && ledLevel < 255) {
        ledLevel += 25;
        ledcWrite(pwmChannel, ledLevel);
        Serial.print("💡 Luminosité augmentée : ");
        Serial.println(ledLevel);
      }
      break;

    case 0x90: // GAUCHE : ouvrir porte
      servoPos = 90;
      myServo.write(servoPos);
      doorState = "Ouverte";
      Serial.println("🚪 Porte ouverte");
      break;

    case 0xE0: // DROITE : fermer porte
      servoPos = 180;
      myServo.write(servoPos);
      doorState = "Fermée";
      Serial.println("🚪 Porte fermée");
      break;

    default:
      Serial.println("❌ Touche non gérée");
      break;
  }

  // 🔹 Affichage global après chaque action
  Serial.print("👉 État actuel : LED ");
  Serial.print(ledState ? "ON" : "OFF");
  if (ledState) {
    Serial.print(" | Luminosité = ");
    Serial.print(ledLevel);
  }
  Serial.print(" | Porte ");
  Serial.println(doorState);

  delay(200); // petit délai pour éviter les doubles triggers
}
