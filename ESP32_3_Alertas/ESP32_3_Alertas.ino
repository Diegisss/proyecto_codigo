// ESP32 #3 - ALERTAS: semáforo (LED verde/amarillo/rojo) y buzzer según el estado que manda el ESP32 #1.
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

typedef struct __attribute__((packed)) { float nivel; float velocidad; uint8_t estado; uint8_t sensorOk; uint32_t seq; } Paquete;
enum { NORMAL, PRECAUCION, PELIGRO, FALLO };
const int LED_V = 25, LED_A = 26, LED_R = 27, BUZZER = 23;

volatile uint8_t estado = FALLO; volatile uint32_t ultimoRx = 0;

#if ESP_ARDUINO_VERSION_MAJOR >= 3
void alRecibir(const esp_now_recv_info_t*, const uint8_t* d, int len) {
#else
void alRecibir(const uint8_t*, const uint8_t* d, int len) {
#endif
  if (len != sizeof(Paquete)) return;
  Paquete p; memcpy(&p, d, sizeof(p)); estado = p.estado; ultimoRx = millis();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_V, OUTPUT); pinMode(LED_A, OUTPUT); pinMode(LED_R, OUTPUT); pinMode(BUZZER, OUTPUT);
  WiFi.mode(WIFI_STA); WiFi.disconnect();
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() != ESP_OK) { Serial.println("Error ESP-NOW"); return; }
  esp_now_register_recv_cb(alRecibir);
}

void loop() {
  bool sinEnlace = (millis() - ultimoRx > 8000);
  uint8_t e = sinEnlace ? FALLO : estado;
  bool pulso = (millis() / 400) % 2;                 // parpadeo
  digitalWrite(LED_V, e == NORMAL);
  digitalWrite(LED_A, e == PRECAUCION || (e == FALLO && pulso));
  digitalWrite(LED_R, e == PELIGRO);
  digitalWrite(BUZZER, e == PELIGRO && pulso);       // la alarma sigue aunque falle el panel
  delay(20);
}
