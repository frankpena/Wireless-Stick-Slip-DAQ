// --- RECEPTOR CON DISEÑO  ---
#include <ESP8266WiFi.h>
#include <espnow.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

struct __attribute__((packed)) SensorData {
    float ax, ay, az;
    float weight;
};

SensorData incoming;

// Variables para detectar variaciones
float p_ax = 0, p_ay = 0, p_az = 0, p_w = 0;
bool var_x = false, var_y = false, var_z = false, var_w = false;

// Umbrales de sensibilidad (Ajusta estos valores si quieres que el punto sea más o menos sensible)
const float THRESH_ACCEL = 0.01; // Variación mínima de 0.05 m/s2 para mostrar el punto
const float THRESH_WEIGHT = 0.005; // Variación mínima de 0.01 kg para mostrar el punto

// Control del cronómetro
unsigned long startTime = 0;
bool isMatlabConnected = false;
unsigned long lastDisplayUpdate = 0;

void onDataRecv(uint8_t * mac, uint8_t *data, uint8_t len) {
  if (len == sizeof(incoming)) {
    memcpy(&incoming, data, sizeof(incoming));
    
    // Evaluar si hubo variaciones significativas respecto a la lectura anterior
    if (abs(incoming.ax - p_ax) >= THRESH_ACCEL) { var_x = true; p_ax = incoming.ax; }
    if (abs(incoming.ay - p_ay) >= THRESH_ACCEL) { var_y = true; p_ay = incoming.ay; }
    if (abs(incoming.az - p_az) >= THRESH_ACCEL) { var_z = true; p_az = incoming.az; }
    if (abs(incoming.weight - p_w) >= THRESH_WEIGHT) { var_w = true; p_w = incoming.weight; }

    // Enviar datos crudos a MATLAB
    Serial.printf("%.2f,%.2f,%.2f,%.2f\n", incoming.ax, incoming.ay, incoming.az, incoming.weight);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(4, 5); // D2 y D1
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) while(1);
  
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(onDataRecv);
}

void loop() {
  // Escuchar si MATLAB envía la señal de inicio ("START")
  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    if (msg.indexOf("START") >= 0) {
      startTime = millis();
      isMatlabConnected = true;
    }
  }

  // Actualizar pantalla a 20Hz para no saturar el chip
  if (millis() - lastDisplayUpdate >= 50) {
    lastDisplayUpdate = millis();
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    // ==========================================
    // BANDA AMARILLA (Píxeles Y: 0 a 15)
    // ==========================================
    display.setCursor(0, 0);
    display.print(" Data Acquisition Sys"); 
    
    display.setCursor(0, 8);
    display.print(" Version 1.0");

    // Cronómetro a la derecha
    if (isMatlabConnected) {
      unsigned long elapsed = (millis() - startTime) / 1000;
      display.setCursor(84, 8); 
      display.printf("%02lu:%02lu", elapsed / 60, elapsed % 60);
    } else {
      display.setCursor(84, 8);
      display.print("Wait.");
    }

    // ==========================================
    // BANDA CIAN (Píxeles Y: 16 a 63)
    // ==========================================
    // Aceleración (Lado izquierdo)
    display.setCursor(0, 24);
    display.printf("%c Ax:%6.3f", var_x ? '.' : ' ', incoming.ax);
    var_x = false; 

    display.setCursor(0, 38);
    display.printf("%c Ay:%6.3f", var_y ? '.' : ' ', incoming.ay);
    var_y = false;

    display.setCursor(0, 52);
    display.printf("%c Az:%6.3f", var_z ? '.' : ' ', incoming.az);
    var_z = false;

    // Peso (Lado derecho)
    display.setCursor(70, 28);
    display.printf("%c Weight:", var_w ? '.' : ' ');
    var_w = false;
    
    display.setCursor(75, 42);
    display.printf("%5.2f kg", incoming.weight);

    display.display();
  }
}