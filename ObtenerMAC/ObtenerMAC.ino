#include <WiFi.h>
// Sube esto a CADA ESP32 y anota la MAC que aparece en el Monitor Serial (115200).
void setup(){ Serial.begin(115200); WiFi.mode(WIFI_STA); delay(500); }
void loop(){ Serial.println(WiFi.macAddress()); delay(2000); }
