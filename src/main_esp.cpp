#ifdef ESP
#include "DHT.h"

#define DHTPIN D1
#define DHTTYPE DHT11

#define DUST_PIN D2


#define BLYNK_TEMPLATE_ID           "TMPL5oJg1qQd0"
#define BLYNK_TEMPLATE_NAME         "Quickstart Template"
#define BLYNK_AUTH_TOKEN            "xBzKW-7Nh14jKhFOSPZ31ygUTUH5YtXd"

#define BLYNK_PRINT Serial


#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
char ssid[] = "Livebox-4CC0";
char pass[] = "Patoufe02";

unsigned long lowPulseOccupancy = 0;
unsigned long startTimeDust;
unsigned long startTimeDHT;

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  
  pinMode(DUST_PIN, INPUT);
  
  startTimeDust = millis();
  startTimeDHT = millis();
  
  Serial.println("Mesures: DHT11 et PPD42");
  dht.begin();


  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();
    // DHT
  if (millis() - startTimeDHT > 10000) { // 10 secondes
    Serial.println("Temperature = " + String(dht.readTemperature())+" °C");
    Serial.println("Humidite = " + String(dht.readHumidity())+" %");
    startTimeDHT = millis();
    Blynk.virtualWrite(V0, dht.readTemperature());
    Blynk.virtualWrite(V1, dht.readHumidity());
  }

  // DUST
  lowPulseOccupancy += pulseIn(DUST_PIN, LOW);
  if (millis() - startTimeDust > 30000) { // 30 secondes
    float ratio = lowPulseOccupancy / (30000.0 * 10.0); // %
    
    Serial.print("Dust density: ");
    Serial.print(ratio);
    Serial.println(" %");

    lowPulseOccupancy = 0;
    startTimeDust = millis();
    Blynk.virtualWrite(V2, ratio);
  }
}

#endif