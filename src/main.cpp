#include <Arduino.h>
#include <DHT.h>

// Define the pins that we will use
#define CAPTEUR 33
#define LED 26

// Déclarer le capteur DHT
#define DHTTYPE DHT11
DHT dht(CAPTEUR, DHTTYPE);

void setup() {
  // Initialiser le port série pour le debug
  Serial.begin(115200);
  
  
  pinMode(LED, OUTPUT);
  
  // Initialiser le capteur DHT
  dht.begin();
  
  Serial.println("Démarrage du capteur DHT11...");
}

void loop() {
  // Effectuer une mesure toutes les 5s
  delay(5000);
  
  // Lecture de l'humidité
  float humidity = dht.readHumidity();
  // Lecture de la température 
  float temperature = dht.readTemperature();
  
  // Vérifier si la lecture a échoué
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Erreur de lecture du capteur DHT11!");
    return;
  }
  
  // Afficher l'humidité 
  Serial.print("Humidité: ");
  Serial.print(humidity);
  Serial.println(" %");
  
  // Afficher la température 
  Serial.print("Température: ");
  Serial.print(temperature);
  Serial.println(" °C");
  
  // Séparateur pour plus de lisibilité
  Serial.println("-------------------");
}