#include <Arduino.h>
#include <IRremote.h>

/*
APPUI SUR LA TOUCHE POWER POUR ALLUMER/ÉTEINDRE 
APPUI SUR LA TOUCHE + POUR AUGMENTER LA LUMINOSITÉ
APPUI SUR LA TOUCHE - POUR DIMINUER LA LUMINOSITÉ
*/

/*-----( Constantes et variables )-----*/
const int RECV_PIN = 15;   // Broche du récepteur IR
const int LED_PIN = 23;    // Broche de la LED
int ledLevel = 128;        // Luminosité initiale
bool ledState = false;     // État initial de la LED

// Paramètres PWM
const int pwmChannel = 0;
const int pwmFreq = 5000;
const int pwmResolution = 8;

// 👇 Prototype de la fonction
void translateIR(unsigned long code);

/*-----( Setup )-----*/
void setup() {
  Serial.begin(9600);
  Serial.println("Contrôle éclairage par télécommande IR (ESP32)");

  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);

  ledcSetup(pwmChannel, pwmFreq, pwmResolution);
  ledcAttachPin(LED_PIN, pwmChannel);
}

/*-----( Loop )-----*/
void loop() {
  if (IrReceiver.decode()) {
    unsigned long code = IrReceiver.decodedIRData.command;
    Serial.print("Code reçu : ");
    Serial.println(code, HEX);

    translateIR(code);   // ✅ Maintenant reconnu
    IrReceiver.resume();
  }
}

/*-----( Fonction de traitement du signal IR )-----*/
void translateIR(unsigned long code) {
  switch (code) {
    case 0xA2: // POWER
      ledState = !ledState;
      Serial.println(ledState ? "LED ON" : "LED OFF");
      ledcWrite(pwmChannel, ledState ? ledLevel : 0);
      break;

    case 0x98: // VOL-
      if (ledState && ledLevel > 25) {
        ledLevel -= 25;
        Serial.print("Luminosité : ");
        Serial.println(ledLevel);
        ledcWrite(pwmChannel, ledLevel);
      }
      break;

    case 0x2: // VOL+
      if (ledState && ledLevel < 255) {
        ledLevel += 25;
        Serial.print("Luminosité : ");
        Serial.println(ledLevel);
        ledcWrite(pwmChannel, ledLevel);
      }
      break;

    default:
      Serial.println("Touche non gérée");
      break;
  }
  delay(200);
}
