#ifdef ARDUINO
#include <Arduino.h>

#define DUST_PIN 2

unsigned long lowPulseOccupancy = 0;
unsigned long startTimeDust;


void setup() {
  Serial.begin(115200);
  
  pinMode(DUST_PIN, INPUT);
  
  startTimeDust = millis();
  
  Serial.println("Mesures: PPD42");
}

void loop() {
  // DUST
  lowPulseOccupancy += pulseIn(DUST_PIN, LOW);
  if (millis() - startTimeDust > 30000) { // 30 secondes
    float ratio = lowPulseOccupancy / (30000.0 * 10.0); // %
    
    Serial.print("Dust density: ");
    Serial.print(ratio);
    Serial.println(" %");

    lowPulseOccupancy = 0;
    startTimeDust = millis();

    Serial.println("{ \"dust_density\": " + String(ratio) + " }");
  }
}

#endif