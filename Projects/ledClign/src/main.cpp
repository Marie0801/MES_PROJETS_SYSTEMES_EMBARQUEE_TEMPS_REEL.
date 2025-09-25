#include <Arduino.h>

#define led 27
void setup() {
  // put your setup code here, to run once:
  pinMode(led, OUTPUT);
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
}

void loop() {

  digitalWrite(led, HIGH);// put your main code here, to run repeatedly:
  delay(1000);
  digitalWrite(led, LOW);
  delay(1000); // this speeds up the simulation
}
