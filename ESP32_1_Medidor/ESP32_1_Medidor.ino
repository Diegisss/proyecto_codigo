// ESP32 #1 - MEDIDOR
// Lee el sensor SR04M-2 (pulso de eco), calcula nivel y velocidad
// y los envia por ESP-NOW al Panel (ESP32 #2) y a Alertas (ESP32 #3).
//
// CONEXION DEL SENSOR:
//   Sensor 5V  -> ESP32 3V3
//   Sensor GND -> ESP32 GND
//   Sensor TX  -> ESP32 GPIO16 (D16)
//   Sensor RX  -> sin conectar
// (Si se alimenta a 5 V, el TX necesita divisor 1k/2k antes del GPIO16)
 
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <Preferences.h>
 
// MAC de los otros ESP32
uint8_t MAC_PANEL[]   = {0x58,0x2A,0xBD,0xD4,0xE3,0x88};   // ESP32 #2 (panel web)
uint8_t MAC_ALERTAS[] = {0xE0,0x8C,0xFE,0xE6,0x20,0x18};   // ESP32 #3 (semaforo)
 
// Estructuras compartidas (deben ser IGUALES en los 3 ESP32)
typedef struct __attribute__((packed)) { float nivel; float velocidad; uint8_t estado; uint8_t sensorOk; uint32_t seq; } Paquete;
typedef struct __attribute__((packed)) { float H, box, warn, bad, fast; } Config;
enum { NORMAL, PRECAUCION, PELIGRO, FALLO };
 
// H = distancia del sensor al fondo (cm), borde, precaucion, peligro (cm), subida rapida (cm/min)
Config cfg = {40, 15, 10, 13, 5};
Preferences prefs;
 
const int PIN_ECO = 16;              // TX del sensor
const float ZONA_CIEGA_CM = 20.0;    // el sensor no mide bien por debajo de esto
uint32_t seq = 0; int rapidas = 0, fallas = 0;
const int N = 10; float hN[N]; uint32_t hT[N]; int hCount = 0;
 
void addPeer(uint8_t* mac) {
  esp_now_peer_info_t p = {};
  memcpy(p.peer_addr, mac, 6);
  p.channel = 0;
  p.encrypt = false;
  esp_now_add_peer(&p);
}
 
// El panel puede mandar nuevos umbrales; se guardan en memoria
#if ESP_ARDUINO_VERSION_MAJOR >= 3
void alRecibir(const esp_now_recv_info_t*, const uint8_t* d, int len) {
#else
void alRecibir(const uint8_t*, const uint8_t* d, int len) {
#endif
  if (len == sizeof(Config)) {
    memcpy(&cfg, d, sizeof(cfg));
    prefs.putBytes("cfg", &cfg, sizeof(cfg));
  }
}
 
// El SR04M-2 mide solo y manda la distancia como pulso en ALTO.
// Devuelve la distancia en cm, o -1 si no llega pulso.
float leerDistanciaCm() {
  unsigned long us = pulseIn(PIN_ECO, HIGH, 100000);   // espera hasta 100 ms
  if (us == 0) return -1;
  return us * 0.0343 / 2.0;
}
 
// Mediana de 5 lecturas validas (descarta ecos falsos)
float medianaDistancia() {
  float v[5]; int k = 0;
  for (int i = 0; i < 5; i++) {
    float d = leerDistanciaCm();
    if (d >= ZONA_CIEGA_CM && d < 600) v[k++] = d;
    delay(20);
  }
  if (k < 3) return -1;
  for (int i = 0; i < k; i++)
    for (int j = i + 1; j < k; j++)
      if (v[j] < v[i]) { float t = v[i]; v[i] = v[j]; v[j] = t; }
  return v[k / 2];
}
 
// Velocidad de subida en cm/min usando ~10 s de historial
float calcVelocidad(float nivel) {
  uint32_t now = millis();
  if (hCount == N) {
    memmove(hN, hN + 1, (N - 1) * sizeof(float));
    memmove(hT, hT + 1, (N - 1) * sizeof(uint32_t));
    hCount--;
  }
  hN[hCount] = nivel; hT[hCount++] = now;
  if (hCount < 4) return 0;
  float dt = (now - hT[0]) / 60000.0;
  return dt > 0 ? (nivel - hN[0]) / dt : 0;
}
 
void setup() {
  Serial.begin(115200);
  pinMode(PIN_ECO, INPUT_PULLDOWN);
 
  prefs.begin("rio", false);
  if (prefs.getBytesLength("cfg") == sizeof(cfg)) prefs.getBytes("cfg", &cfg, sizeof(cfg));
 
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);   // mismo canal en los 3 ESP32
 
  if (esp_now_init() != ESP_OK) { Serial.println("Error ESP-NOW"); return; }
  addPeer(MAC_PANEL);
  addPeer(MAC_ALERTAS);
  esp_now_register_recv_cb(alRecibir);
 
  Serial.print("MAC de este medidor (ponla en MAC_MEDIDOR del panel): ");
  Serial.println(WiFi.macAddress());
  Serial.printf("Medidor listo | H = %.1f cm\n", cfg.H);
}
 
void loop() {
  Paquete p = {};
  float d = medianaDistancia();
 
  if (d < 0) {
    if (++fallas >= 3) { p.estado = FALLO; p.sensorOk = 0; }   // no asumir nivel normal
    else { delay(500); return; }
  } else {
    fallas = 0;
    p.sensorOk = 1;
    p.nivel = max(0.0f, cfg.H - d);                 // Nivel = H - D
    p.velocidad = calcVelocidad(p.nivel);           // cm/min
    rapidas = (p.velocidad >= cfg.fast) ? rapidas + 1 : 0;
    p.estado = (p.nivel >= cfg.bad) ? PELIGRO
             : ((p.nivel >= cfg.warn || rapidas >= 3) ? PRECAUCION : NORMAL);
  }
 
  p.seq = ++seq;
  esp_now_send(MAC_PANEL,   (uint8_t*)&p, sizeof(p));
  esp_now_send(MAC_ALERTAS, (uint8_t*)&p, sizeof(p));
 
  Serial.printf("D=%.1f cm  nivel=%.1f cm  vel=%.1f cm/min  estado=%d\n",
                d, p.nivel, p.velocidad, p.estado);
  delay(500);
}