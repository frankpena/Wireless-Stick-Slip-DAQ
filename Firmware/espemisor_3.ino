// ------------ Emisor (TX) ------------
// Cargar en: Wemos D1 Mini Tipo C (Placa: LOLIN(WEMOS) D1 R2 & mini)

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <espnow.h>
#include <Wire.h>
#include "MPU9250.h"
#include "HX711.h"

// Tu dirección MAC del receptor
uint8_t broadcastAddress[] = {0x8C, 0xAA, 0xB5, 0x15, 0xBB, 0x46}; 

// Estructura reducida para máxima velocidad
struct __attribute__((packed)) SensorData {
    float ax, ay, az;
    float weight;
};

// Constructor vacío
MPU9250 mpu; 
HX711 scale;
SensorData sensorData;

unsigned long lastMpuMillis = 0;
const long mpuInterval = 10; // 100Hz

// Pines I2C para Wemos D1 Mini (D2 = SDA, D1 = SCL)
const int SDApin = 4;
const int SCLpin = 5;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  
  // --- Inicializar MPU9250 con Máxima Sensibilidad ---
  Wire.begin(SDApin, SCLpin);
  Wire.setClock(400000);
  
  // Crea un objeto de configuración
  MPU9250Setting setting;
  
  // Cambia solo la escala del acelerómetro a +/- 2G (Máxima sensibilidad)
  setting.accel_fs_sel = ACCEL_FS_SEL::A2G; 
  
  // Inicializamos el sensor pasándole la dirección y nuestra configuración
  if (!mpu.setup(0x68, setting)) {
    Serial.println("Error MPU9250 no responde");
    while(1) { delay(1000); }
  }
  
  // --- Inicializar HX711 ---
  scale.begin(14, 12); // DOUT: D5 (GPIO14), SCK: D6 (GPIO12)
  
  // Aplicar TU factor de calibración exacto
  scale.set_scale(-206250.0); 
  scale.tare(); // Pone la balanza a cero al encender el sistema
  
  // --- Inicializar ESP-NOW ---
  if (esp_now_init() != 0) {
    Serial.println("Error iniciando ESP-NOW");
    return;
  }
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_add_peer(broadcastAddress, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);
  
  Serial.println("Emisor listo y transmitiendo...");
}

void loop() {
  if (millis() - lastMpuMillis >= mpuInterval) {
    lastMpuMillis = millis();
    
    // Sintaxis de lectura de tu librería
    if (mpu.update()) {
        sensorData.ax = mpu.getAccX();
        sensorData.ay = mpu.getAccY();
        sensorData.az = mpu.getAccZ();
    }
    
    // Lectura del peso
    if (scale.is_ready()) {
      sensorData.weight = scale.get_units(1);
    }

    // Enviar datos
    esp_now_send(broadcastAddress, (uint8_t *) &sensorData, sizeof(sensorData));
  }
}