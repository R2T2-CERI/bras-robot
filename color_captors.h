#ifndef COLOR_CAPTORS_H
#define COLOR_CAPTORS_H

#include <Arduino.h>
#include <Wire.h>
#include "CROZONE_VEML6040.h"

#define MUX 0x70

CROZONE_VEML6040 VEML(&Wire);

uint16_t r, g, b, w;
uint8_t couleur;

/**
* Permet de choisir le n-ieme capteur sur le multiplexeur.
* Valeur de i allant de 0 à 7.
*/
void n_capteur(uint8_t i) {
  if (i > 7 || i < 0)
    return;

  Wire.beginTransmission(MUX);
  Wire.write(1 << i);
  Wire.endTransmission();
}

/**
* Permet d'initialiser la configuration des capteurs.
* VEML6040_IT_MS est très important, c'est le temps d'exposition, plus il est long plus les mesures prennent du temps.
* Les valeurs mesurées changent en fonction de l'exposition.
*/
void initialiserCapteurs() {
  for (uint8_t i = 0; i < 4; i++) {
    n_capteur(i);

    if (VEML.begin()) {
      VEML.setConfiguration(VEML6040_IT_80MS, VEML6040_TRIG_DISABLE, VEML6040_AF_AUTO, VEML6040_ON);
      Serial.print("Capteur n° ");
      Serial.print(i);
      Serial.println(" pret.");
    } else {
      Serial.print("Erreur capteur ");
      Serial.println(i);
    }
  }
}

#endif