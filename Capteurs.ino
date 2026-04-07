#include "color_captors.h"
#include "servos.h"
#include <SoftwareSerial.h>

String inputBuffer = "";

#define PIN_RECEPTION 2
#define PIN_EMISSION 3

SoftwareSerial liaison(2, 3);

void setup() {
  Serial.begin(115200);
  liaison.begin(9600);
  delay(1000);
  Serial.println("--- DEBUT DU SETUP ---");

  Wire.begin();
  Serial.println("1. I2C initialise");

  initialiserCapteurs();
  Serial.println("2. Capteurs initialises");

  initialiserServos();
  Serial.println("3. Servos initialises");

  Serial.println("--- SYSTEME PRET ---");
}

void executerPriseAutomatique(bool cibleJaune) {
  for (uint8_t i = 0; i < NB_SERVOS; i++) {
    n_capteur(i);
    bool estJaune = VEML.getWhite() > (600 - (i & 1 ? 120 : 0));
    bougerServo(i, (estJaune == cibleJaune) ? PULSE_MAX_US : PULSE_MID_US);
  }
}

void traiterCommande(String cmd) {
  cmd.trim();
  cmd.toUpperCase();

  if (cmd == "R") relacherTout();
  else if (cmd == "PB") executerPriseAutomatique(false);
  else if (cmd == "PJ") executerPriseAutomatique(true);
  else if (cmd == "BG") bougerServo(5, PULSE_MAX_US);
  else if (cmd == "BD") bougerServo(6, PULSE_MAX_US);
  else {
    int sep = cmd.indexOf(' ');
    if (sep < 1) return;

    uint16_t p = cmd.substring(sep + 1).toInt();
    if (p < PULSE_MID_US || p > PULSE_MAX_US) return;

    String ids = cmd.substring(0, sep);
    for (uint8_t k = 0; k < ids.length(); k++) {
      if (ids[k] >= '0' && ids[k] <= '3') bougerServo(ids[k] - '0', p);
    }
  }
}

void loop() {
  while (liaison.available()) {
    char c = liaison.read();    
    if (c == '\n' || c == '\r') {
      if (inputBuffer.length() > 0) {
        traiterCommande(inputBuffer);
        Serial.println(inputBuffer);
        inputBuffer = "";
      }
    } 
    else {
      inputBuffer += c;
    }
  }

  while (Serial.available()) {
    char c = Serial.read();    
    if (c == '\n' || c == '\r') {
      if (inputBuffer.length() > 0) {
        traiterCommande(inputBuffer);
        inputBuffer = "";
      }
    } 
    else {
      inputBuffer += c;
    }
  }
}