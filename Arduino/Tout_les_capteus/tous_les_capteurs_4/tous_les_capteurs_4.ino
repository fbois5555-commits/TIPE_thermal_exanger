#include <OneWire.h>
#include <DallasTemperature.h>

// --- Configuration des capteurs de température ---
#define ONE_WIRE_BUS 4  // Pin pour les capteurs DS18B20
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

DeviceAddress probes[4];  // Adresses des sondes
int numberOfProbes = 0;   // Nombre de sondes détectées

// --- Configuration des débitmètres ---
const int flowMeterPins[] = {2, 3};  // Pins pour les débitmètres
volatile int pulseCounts[2] = {0, 0};  // Compteurs d'impulsions
float flowRates[2];  // Débits en litres par minute
const float CALIBRATION_FACTOR = 7.5;  // Facteur de calibration des débitmètres

// --- Variables de temps ---
unsigned long previousTime = 0;

void setup() {
  Serial.begin(115200);  // Baud rate élevé pour le traceur série
  sensors.begin();
  numberOfProbes = sensors.getDeviceCount();
  if (numberOfProbes > 4) numberOfProbes = 4;  // Limiter à 4 sondes

  // Initialisation des sondes de température
  Serial.println("Initialisation des sondes de température...");
  for (int i = 0; i < numberOfProbes; i++) {
    if (sensors.getAddress(probes[i], i)) {
      Serial.print("Sonde ");
      Serial.print(i + 1);
      Serial.print(" : ");
      printAddress(probes[i]);
      Serial.println();
    } else {
      Serial.print("Erreur : Sonde ");
      Serial.print(i + 1);
      Serial.println(" non détectée !");
    }
  }
  sensors.setResolution(10);  // Réglage de la résolution à 10 bits

  // Initialisation des débitmètres
  for (int i = 0; i < 2; i++) {
    pinMode(flowMeterPins[i], INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(flowMeterPins[i]),
                    (i == 0 ? flowMeterCounter0 : flowMeterCounter1), RISING);
  }

  Serial.println("Initialisation terminée.");
}

void loop() {
  unsigned long currentTime = millis();
  if (currentTime - previousTime >= 250) {
    sensors.requestTemperatures();  // Mesure des températures

    // --- Affichage des températures ---
    Serial.print("Températures : ");
    for (int i = 0; i < 4; i++) {
      if (i < numberOfProbes) {
        float temp = sensors.getTempC(probes[i]);
        if (temp == -127.0) {
          Serial.print("Sonde ");
          Serial.print(i + 1);
          Serial.print(": Erreur ");
        } else {
          Serial.print("Sonde ");
          Serial.print(i + 1);
          Serial.print(": ");
          Serial.print(temp, 2);
          Serial.print(" °C ");
        }
      } else {
        Serial.print("Sonde ");
        Serial.print(i + 1);
        Serial.print(": NC ");  // Non connecté
      }
    }
    Serial.println();

    // --- Affichage des débits ---
    Serial.print("Débits : ");
    for (int i = 0; i < 2; i++) {
      float frequency = pulseCounts[i] * 4;  // Ajusté pour 250 ms
      flowRates[i] = frequency / CALIBRATION_FACTOR;  // Calcul du débit
      Serial.print("Débitmètre ");
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(flowRates[i], 2);
      Serial.print(" L/min ");
      pulseCounts[i] = 0;  // Réinitialiser le compteur
    }
    Serial.println();

    previousTime = currentTime;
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
    if (i < 7) Serial.print(":");
  }
}
