// bon courage pour trouver les bibliothèques
#include <OneWire.h>
#include <DallasTemperature.h>

// --- Configuration des capteurs de température ---
#define ONE_WIRE_BUS 4  // Pin pour les capteurs DS18B20
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

DeviceAddress probes[4];
int numberOfProbes = 0;
int k = 0;

// --- Configuration des débitmètres ---
const int flowMeterPins[] = {2, 3};  // Pins pour les débitmètres
volatile int pulseCounts[2] = {0, 0};
float flowRates[2];
const float CALIBRATION_FACTOR = 7.5*2.4;

unsigned long previousTime = 0;

void setup() {
  Serial.begin(115200);  // Augmenter la vitesse pour le traceur série
  sensors.begin(); // initialisation des sondes 
  numberOfProbes = sensors.getDeviceCount();
  if (numberOfProbes > 4) numberOfProbes = 4;

  for (int i = 0; i < numberOfProbes; i++) {
    sensors.getAddress(probes[i], i);
  }

  for (int i = 0; i < 2; i++) {
    pinMode(flowMeterPins[i], INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(flowMeterPins[i]), 
                    (i == 0 ? flowMeterCounter0 : flowMeterCounter1), RISING);
  }
}

void loop() {
  unsigned long currentTime = millis();
  if (currentTime - previousTime >= 250) {
    sensors.requestTemperatures();  // Mesure des températures

    // Affichage compact des températures
    Serial.print("T: ");
    for (int i = 0; i < numberOfProbes; i++) {
      float temp = sensors.getTempC(probes[i]);
      Serial.print(temp == -127.0 ? "Err " : String(temp, 2) + " ");
    }

    // Affichage compact des débits
    Serial.print("D: ");
    for (int i = 0; i < 2; i++) {
      float frequency = pulseCounts[i] * 4;  // Ajusté pour 250 ms
      flowRates[i] = frequency / CALIBRATION_FACTOR;
      Serial.print(String(flowRates[i], 2) + " ");
      pulseCounts[i] = 0;  // Réinitialiser le compteur
    }
    k = k + 1;
    //Serial.print(k); car pose trop de problème pour le programme python
    Serial.println();
    previousTime = currentTime;
  }
}

// --- Fonctions d'interruption pour les débitmètres ---
void flowMeterCounter0() { pulseCounts[0]++; }
void flowMeterCounter1() { pulseCounts[1]++; }
