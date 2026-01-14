#include <Arduino.h>
#include <DHT.h>
#include "esp_sleep.h"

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
  
  Serial.println("Démarrage");
  
  // Petite pause 
  delay(2000);
  
  // Lecture de l'humidité
  float humidity = dht.readHumidity();
  // Lecture de la températuree
  float temperature = dht.readTemperature();
  
  // Vérifier si la lecture a échoué
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Erreur");
  } else {
    // Afficher l'humidité 
    Serial.print("\nHumidité: ");
    Serial.print(humidity);
    Serial.println(" %");
    
    // Afficher la température 
    Serial.print("Température: ");
    Serial.print(temperature);
    Serial.println(" °C");
  }
  
  // Configuration du Deep Sleep
  Serial.println("\nDeep Sleep pendant 5 secondes");
  
  // Attendre que tous les messages soient envoyés
  Serial.flush();
  
  // Configurer le réveil par timer
  esp_sleep_enable_timer_wakeup(5000000); 
  
  // Entrer en Deep Sleep
  esp_deep_sleep_start();
  
}

void loop() {
 
}