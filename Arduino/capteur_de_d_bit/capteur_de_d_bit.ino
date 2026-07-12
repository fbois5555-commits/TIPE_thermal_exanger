// Broche de signal du débitmètre
const int pinDebitmetre = 2;

// Variables pour calculer le débit
volatile int nbImpulsions;
unsigned long tempsPrecedent;
float debit;  // Débit en litres par minute (L/min)

// Facteur de calibration pour le YFS201
const float FACTEUR_CALIBRATION = 7.5;

void setup() {
  Serial.begin(9600);
  pinMode(pinDebitmetre, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pinDebitmetre), comptageImpulsion, RISING);
  tempsPrecedent = millis();
}

void loop() {
  // Délai pour calculer le débit toutes les 1 seconde
  if (millis() - tempsPrecedent > 50) {
    detachInterrupt(digitalPinToInterrupt(pinDebitmetre));

    // Calcul du débit (nombre d'impulsions en 1 seconde * facteur de calibration)
    debit = (nbImpulsions / FACTEUR_CALIBRATION);
    Serial.print("Débit : ");
    Serial.print(debit);
    Serial.println(" L/min");

    nbImpulsions = 0;
    tempsPrecedent = millis();

    // Réattache l'interruption
    attachInterrupt(digitalPinToInterrupt(pinDebitmetre), comptageImpulsion, RISING);
  }
}

// Fonction d'interruption pour compter les impulsions
void comptageImpulsion() {
  nbImpulsions++;
}
