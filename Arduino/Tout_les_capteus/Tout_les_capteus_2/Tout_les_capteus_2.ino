#include <OneWire.h>
#include <DallasTemperature.h>
#include <PinChangeInterrupt.h>  // Library for pin change interrupts

// --- Définition des capteurs de température (DS18B20) ---
#define ONE_WIRE_BUS 7  // Pin utilisé pour les capteurs DS18B20
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// Adresses uniques des sondes
DeviceAddress probes[4];  // Tableau pour stocker les adresses des sondes
int numberOfProbes = 0;   // Nombre de sondes détectées

// --- Configuration des débitmètres ---
const int flowMeterPins[] = {2, 3, 4, 5};  // Broches connectées aux débitmètres
volatile int pulseCounts[4] = {0, 0, 0, 0};  // Compteurs d'impulsions pour chaque débitmètre
float flowRates[4];  // Débits en litres par minute (L/min)
const float CALIBRATION_FACTOR = 7.5;  // Facteur de calibration

// Variables pour la gestion du temps
unsigned long previousTime = 0;

void setup() {
  Serial.begin(9600);

  // --- Initialisation des capteurs de température ---
  sensors.begin();
  numberOfProbes = sensors.getDeviceCount();  // Compte les sondes connectées

  if (numberOfProbes > 4) numberOfProbes = 4;  // Limite à 4 sondes max
  for (int i = 0; i < numberOfProbes; i++) {
    if (!sensors.getAddress(probes[i], i)) {
      Serial.print("Erreur : Impossible de lire l'adresse de la sonde ");
      Serial.println(i);
    }
  }

  // --- Configuration des débitmètres ---
  for (int i = 0; i < 4; i++) {
    pinMode(flowMeterPins[i], INPUT_PULLUP);  // Configure les broches en entrée avec pull-up
    attachPCINT(digitalPinToPCINT(flowMeterPins[i]), flowMeterCounter0 + i, RISING);  // Attache les interruptions
  }
}

void loop() {
  unsigned long currentTime = millis();

  // Calcul toutes les 1 seconde
  if (currentTime - previousTime >= 1000) {
    // Désactive les interruptions pour effectuer les calculs
    for (int i = 0; i < 4; i++) {
      detachPCINT(digitalPinToPCINT(flowMeterPins[i]));
    }

    // --- Lecture des températures ---
    Serial.print("Températures (°C) : ");
    for (int i = 0; i < 4; i++) {
      if (i < numberOfProbes) {
        float temp = sensors.getTempC(probes[i]);
        if (temp == -127.00) {  // Si la valeur est -127°C, c'est une erreur de lecture
          Serial.print("Erreur ");
        } else {
          Serial.print(temp, 2);
          Serial.print(" ");
        }
      } else {
        Serial.print("NC ");  // Indique "Non Connecté"
      }
    }
    Serial.println();

    // --- Calcul des débits ---
    Serial.print("Débits (L/min) : ");
    for (int i = 0; i < 4; i++) {
      // Conversion du nombre d'impulsions en fréquence (Hz), puis en débit
      float frequency = pulseCounts[i];
      flowRates[i] = frequency / CALIBRATION_FACTOR;
      Serial.print(flowRates[i], 2);  // Affiche avec 2 décimales
      Serial.print(" ");
      pulseCounts[i] = 0;  // Réinitialise le compteur d'impulsions
    }
    Serial.println();

    // Réactive les interruptions
    for (int i = 0; i < 4; i++) {
      attachPCINT(digitalPinToPCINT(flowMeterPins[i]), flowMeterCounter0 + i, RISING);
    }

    previousTime = currentTime;  // Met à jour le temps précédent
  }
}

// --- Fonctions d'interruption pour chaque débitmètre ---
void flowMeterCounter0() { pulseCounts[0]++; }
void flowMeterCounter1() { pulseCounts[1]++; }
void flowMeterCounter2() { pulseCounts[2]++; }
void flowMeterCounter3() { pulseCounts[3]++; }
