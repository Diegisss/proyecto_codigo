// ESP32 #2 - PANEL: recibe por ESP-NOW, crea la red Wi-Fi "MONITOREO_RIO" y sirve la página web.
#include <WiFi.h>
#include <WebServer.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "pagina.h"                      // contiene la página (INDEX_HTML)

uint8_t MAC_MEDIDOR[] = {0xAA,0xBB,0xCC,0xDD,0xEE,0x01};   // >>> MAC del ESP32 #1 <<<

typedef struct __attribute__((packed)) { float nivel; float velocidad; uint8_t estado; uint8_t sensorOk; uint32_t seq; } Paquete;
typedef struct __attribute__((packed)) { float H, box, warn, bad, fast; } Config;
const char* NOMBRES[] = {"NORMAL", "PRECAUCION", "PELIGRO", "FALLO"};

WebServer server(80);
Paquete ultimo = {}; volatile uint32_t ultimoRx = 0;

#if ESP_ARDUINO_VERSION_MAJOR >= 3
void alRecibir(const esp_now_recv_info_t*, const uint8_t* d, int len) {
#else
void alRecibir(const uint8_t*, const uint8_t* d, int len) {
#endif
  if (len != sizeof(Paquete)) return;
  memcpy(&ultimo, d, sizeof(Paquete)); ultimoRx = millis();
}

void enviarDatos() {
  long edad = ultimoRx ? (long)(millis() - ultimoRx) : -1;
  char js[200];
  snprintf(js, sizeof(js), "{\"nivel\":%.1f,\"velocidad\":%.1f,\"estado\":\"%s\",\"ok\":%s,\"edad\":%ld}",
           ultimo.nivel, ultimo.velocidad, NOMBRES[ultimo.estado > 3 ? 3 : ultimo.estado], ultimo.sensorOk ? "true" : "false", edad);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", js);
}

float numero(const String& s, const char* k) {
  int i = s.indexOf(String("\"") + k + "\":");
  return i < 0 ? NAN : s.substring(i + strlen(k) + 3).toFloat();
}

void recibirConfig() {                   // la página manda los umbrales; se reenvían al ESP32 #1
  String b = server.arg("plain");
  Config c = { numero(b,"H"), numero(b,"box"), numero(b,"warn"), numero(b,"bad"), numero(b,"fast") };
  if (isnan(c.H) || isnan(c.box) || isnan(c.warn) || isnan(c.bad) || isnan(c.fast)) { server.send(400, "text/plain", "config invalida"); return; }
  esp_now_send(MAC_MEDIDOR, (uint8_t*)&c, sizeof(c));
  server.send(200, "text/plain", "ok");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP("MONITOREO_RIO", "rio12345", 1);          // canal 1 = el mismo que usan #1 y #3
  Serial.print("Panel en http://"); Serial.println(WiFi.softAPIP());   // 192.168.4.1
  if (esp_now_init() != ESP_OK) { Serial.println("Error ESP-NOW"); return; }
  esp_now_peer_info_t p = {}; memcpy(p.peer_addr, MAC_MEDIDOR, 6); p.channel = 0; p.encrypt = false; esp_now_add_peer(&p);
  esp_now_register_recv_cb(alRecibir);
  server.on("/", []() { server.send(200, "text/html; charset=utf-8", INDEX_HTML); });
  server.on("/api/data", HTTP_GET, enviarDatos);
  server.on("/api/config", HTTP_POST, recibirConfig);
  server.begin();
}

void loop() { server.handleClient(); }
