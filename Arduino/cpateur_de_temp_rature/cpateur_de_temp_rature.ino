#include <OneWire.h>
#include <DallasTemperature.h>

// Broche de données du DS18B20
#define ONE_WIRE_BUS 7

// Initialisation des bibliothèques
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature capteur(&oneWire);

void setup() {
  Serial.begin(9600);
  capteur.begin();
}

void loop() {
  capteur.requestTemperatures(); // Demande de mesure au capteur
  float temperatureC = capteur.getTempCByIndex(0); // Récupération de la température

  // Vérification de la connexion du capteur en utilisant -127.0 °C comme valeur de déconnexion
  if (temperatureC == -127.0) {
    Serial.println("Erreur : Capteur non détecté");
  } else {
    Serial.print("Température : ");
    Serial.print(temperatureC);
    Serial.println(" °C");
  }

  delay(500); // Délai d'une seconde avant la prochaine mesure
}
