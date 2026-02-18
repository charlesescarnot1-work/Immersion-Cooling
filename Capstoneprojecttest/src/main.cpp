#include <Arduino.h>

// Définition des broches
const int stepPin = 3;
const int dirPin = 2;

// Paramètres
int period = 400;           // Vitesse (plus le chiffre est petit, plus ça va vite)
int distance_mm = 500;      // La distance à parcourir en mm
float steps_per_mm = 100.0; // REMPLACEZ PAR VOTRE VALEUR CALIBRÉE

void setup() {
  // Configuration des broches en sortie
  pinMode(stepPin, OUTPUT);
  pinMode(dirPin, OUTPUT);
}

void loop() {
  // Calcul du nombre de pas à faire (basé sur la distance demandée)
  long steps_to_do = (long)(steps_per_mm * distance_mm);

  // ==================================================
  // MOUVEMENT 1 : ALLER (Direction HIGH)
  // ==================================================
  digitalWrite(dirPin, HIGH); 

  for (long x = 0; x < steps_to_do; x++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(period / 2);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(period / 2);
  }

  // Pause de 1 seconde (1000 ms)
  delay(1000);

  // ==================================================
  // MOUVEMENT 2 : RETOUR (Direction LOW)
  // ==================================================
  digitalWrite(dirPin, LOW); 

  // On refait exactement la même boucle de pas, mais dans l'autre sens
  for (long x = 0; x < steps_to_do; x++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(period / 2);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(period / 2);
  }

  // Pause de 1 seconde avant de recommencer tout le cycle
  delay(1000);
}