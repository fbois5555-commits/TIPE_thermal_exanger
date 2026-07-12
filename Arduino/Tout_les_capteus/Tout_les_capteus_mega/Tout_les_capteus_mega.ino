#include <OneWire.h>
#include <DallasTemperature.h>

// --- Configuration des capteurs de température ---
#define ONE_WIRE_BUS 4  // Pin utilisée pour les capteurs DS18B20
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// Adresses uniques des sondes (jusqu'à 4 sondes)
DeviceAddress probes[4];
int numberOfProbes = 0;  // Nombre de sondes détectées

// --- Configuration des débitmètres ---
const int flowMeterPins[] = {2, 3};  // Pins utilisées pour les débitmètres
volatile int pulseCounts[2] = {0, 0};  // Compteurs d'impulsions pour les débitmètres
float flowRates[2];  // Débits en litres par minute (L/min)
const float CALIBRATION_FACTOR = 7.5;  // Facteur de calibration des débitmètres

// --- Variables de temps ---
unsigned long previousTime = 0;

void setup() {
  Serial.begin(9600);

  // --- Initialisation des capteurs de température ---
  sensors.begin();
  numberOfProbes = sensors.getDeviceCount();
  if (numberOfProbes > 4) numberOfProbes = 4;  // Limiter à 4 sondes

  Serial.println("Initialisation des sondes de température...");
  for (int i = 0; i < numberOfProbes; i++) {
    if (!sensors.getAddress(probes[i], i)) {
      Serial.print("Erreur : Impossible de lire l'adresse de la sonde ");
      Serial.println(i);
    } else {
      Serial.print("Sonde ");
      Serial.print(i);
      Serial.print(" adresse : ");
      printAddress(probes[i]);
      Serial.println();
    }
  }
  sensors.setResolution(10);  // Réglage de la résolution à 10 bits

  // --- Initialisation des débitmètres ---
  for (int i = 0; i < 2; i++) {
    pinMode(flowMeterPins[i], INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(flowMeterPins[i]),
                    (i == 0 ? flowMeterCounter0 : flowMeterCounter1), RISING);
  }

  Serial.println("Initialisation terminée.");
}

void loop() {
  unsigned long currentTime = millis();

  // Effectuer les calculs toutes les 250 ms
  if (currentTime - previousTime >= 250) {
    sensors.requestTemperatures();  // Démarre la conversion des températures

    // --- Lecture des températures ---
    Serial.print("Températures (°C) : ");
    for (int i = 0; i < 4; i++) {
      if (i < numberOfProbes) {
        float temp = sensors.getTempC(probes[i]);
        if (temp == -127.00) {  // Erreur de lecture
          Serial.print("Erreur ");
        } else {
          Serial.print(temp, 2);
          Serial.print(" ");
        }
      } else {
        Serial.print("NC ");  // Non connecté
      }
    }
    Serial.println();

    // --- Calcul des débits ---
    Serial.print("Débits (L/min) : ");
    for (int i = 0; i < 2; i++) {
      float frequency = pulseCounts[i] * 4;  // Ajustement pour fréquence sur 250 ms
      flowRates[i] = frequency / CALIBRATION_FACTOR;  // Calcul du débit
      Serial.print(flowRates[i], 2);
      Serial.print(" ");
      pulseCounts[i] = 0;  // Réinitialisation du compteur
    }
    Serial.println();

    previousTime = currentTime;  // Mise à jour du temps précédent
  }
}

// --- Fonctions d'interruption pour les débitmètres ---
void flowMeterCounter0() { pulseCounts[0]++; }
void flowMeterCounter1() { pulseCounts[1]++; }

// Fonction pour afficher l'adresse d'une sonde DS18B20
void printAddress(DeviceAddress address) {
  for (uint8_t i = 0; i < 8; i++) {
    if (address[i] < 16) Serial.print("0");
    Serial.print(address[i], HEX);
  }
}
