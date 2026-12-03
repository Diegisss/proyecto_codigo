// ESP32 #1 - MEDIDOR: lee el SR04M-2 (UART), calcula nivel y velocidad y los envía por ESP-NOW.
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <Preferences.h>

// >>> PON AQUÍ LAS MAC (obtenidas con ObtenerMAC) <<<
uint8_t MAC_PANEL[]   = {0xAA,0xBB,0xCC,0xDD,0xEE,0x02};   // ESP32 #2
uint8_t MAC_ALERTAS[] = {0xAA,0xBB,0xCC,0xDD,0xEE,0x03};   // ESP32 #3

typedef struct __attribute__((packed)) { float nivel; float velocidad; uint8_t estado; uint8_t sensorOk; uint32_t seq; } Paquete;
typedef struct __attribute__((packed)) { float H, box, warn, bad, fast; } Config;
enum { NORMAL, PRECAUCION, PELIGRO, FALLO };

Config cfg = {38, 15, 10, 13, 5};     // H, borde, precaución, peligro, subida rápida (cm, cm/min)
Preferences prefs;
HardwareSerial SensorSerial(2);
const int RX_SENSOR = 16, TX_SENSOR = 17;
const float ZONA_CIEGA_CM = 20.0;
uint32_t seq = 0; int rapidas = 0, fallas = 0;
const int N = 10; float hN[N]; uint32_t hT[N]; int hCount = 0;

void addPeer(uint8_t* mac) { esp_now_peer_info_t p = {}; memcpy(p.peer_addr, mac, 6); p.channel = 0; p.encrypt = false; esp_now_add_peer(&p); }

#if ESP_ARDUINO_VERSION_MAJOR >= 3
void alRecibir(const esp_now_recv_info_t*, const uint8_t* d, int len) {
#else
void alRecibir(const uint8_t*, const uint8_t* d, int len) {
#endif
  if (len == sizeof(Config)) {            // el panel (ESP32 #2) manda nuevos umbrales
    memcpy(&cfg, d, sizeof(cfg));
    prefs.putBytes("cfg", &cfg, sizeof(cfg));
  }
}

// Lee una distancia en cm; -1 si no hay lectura válida. Sirve en modo UART automático o controlado.
float leerDistanciaCm() {
  while (SensorSerial.available()) SensorSerial.read();
  SensorSerial.write(0x55);                 // disparo (se ignora en modo automático)
  uint32_t t0 = millis(); uint8_t b[4]; int n = 0;
  while (millis() - t0 < 200) {
    while (SensorSerial.available()) {
      uint8_t c = SensorSerial.read();
      if (n == 0 && c != 0xFF) continue;
      b[n++] = c;
      if (n == 4) {
        n = 0;
        if (((b[0] + b[1] + b[2]) & 0xFF) == b[3]) {
          uint16_t mm = (b[1] << 8) | b[2];
          if (mm > 0 && mm < 0xFFFF) return mm / 10.0;
        }
      }
    }
  }
  return -1;
}

float medianaDistancia() {                  // mediana de 5 lecturas
  float v[5]; int k = 0;
  for (int i = 0; i < 5; i++) { float d = leerDistanciaCm(); if (d >= ZONA_CIEGA_CM && d < 600) v[k++] = d; delay(20); }
  if (k < 3) return -1;
  for (int i = 0; i < k; i++) for (int j = i + 1; j < k; j++) if (v[j] < v[i]) { float t = v[i]; v[i] = v[j]; v[j] = t; }
  return v[k / 2];
}

float calcVelocidad(float nivel) {          // cm/min usando ~10 s de historial
  uint32_t now = millis();
  if (hCount == N) { memmove(hN, hN + 1, (N - 1) * sizeof(float)); memmove(hT, hT + 1, (N - 1) * sizeof(uint32_t)); hCount--; }
  hN[hCount] = nivel; hT[hCount++] = now;
  if (hCount < 4) return 0;
  float dt = (now - hT[0]) / 60000.0;
  return dt > 0 ? (nivel - hN[0]) / dt : 0;
}

void setup() {
  Serial.begin(115200);
  SensorSerial.begin(9600, SERIAL_8N1, RX_SENSOR, TX_SENSOR);
  prefs.begin("rio", false);
  if (prefs.getBytesLength("cfg") == sizeof(cfg)) prefs.getBytes("cfg", &cfg, sizeof(cfg));
  WiFi.mode(WIFI_STA); WiFi.disconnect();
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);      // mismo canal en los 3 ESP32
  if (esp_now_init() != ESP_OK) { Serial.println("Error ESP-NOW"); return; }
  addPeer(MAC_PANEL); addPeer(MAC_ALERTAS);
  esp_now_register_recv_cb(alRecibir);
  Serial.println("Medidor listo");
}

void loop() {
  Paquete p = {}; float d = medianaDistancia();
  if (d < 0) {
    if (++fallas >= 3) { p.estado = FALLO; p.sensorOk = 0; }    // no asumir nivel normal
    else { delay(500); return; }
  } else {
    fallas = 0; p.sensorOk = 1;
    p.nivel = max(0.0f, cfg.H - d);
    p.velocidad = calcVelocidad(p.nivel);
    rapidas = (p.velocidad >= cfg.fast) ? rapidas + 1 : 0;
    p.estado = (p.nivel >= cfg.bad) ? PELIGRO : ((p.nivel >= cfg.warn || rapidas >= 3) ? PRECAUCION : NORMAL);
  }
  p.seq = ++seq;
  esp_now_send(MAC_PANEL, (uint8_t*)&p, sizeof(p));
  esp_now_send(MAC_ALERTAS, (uint8_t*)&p, sizeof(p));
  Serial.printf("D=%.1f cm  nivel=%.1f cm  vel=%.1f cm/min  estado=%d\n", d, p.nivel, p.velocidad, p.estado);
  delay(500);
}
