#include "HX711.h"

const int LOADCELL_DOUT_PIN = 14; // D5 en NodeMCU
const int LOADCELL_SCK_PIN = 12;  // D6 en NodeMCU

HX711 scale;

// Empezamos con un factor de calibración arbitrario
float calibration_factor = -206250.0;

void setup() {
  Serial.begin(115200);
  Serial.println("--- Sistema de Calibración HX711 ---");
  
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  
  // Establece el factor inicial
  scale.set_scale(calibration_factor); 
  
  // Realiza la tara (pone la balanza a cero)
  scale.tare(); 
  
  Serial.println("Balanza puesta a cero (Tara realizada).");
  Serial.println("Coloca un peso conocido sobre la celda de carga.");
  Serial.println("Usa las teclas '+' o 'a' para AUMENTAR el factor de calibración.");
  Serial.println("Usa las teclas '-' o 'z' para DISMINUIR el factor de calibración.");
}

void loop() {
  // Ajustamos el factor
  scale.set_scale(calibration_factor); 

  // Imprimimos la lectura actual
  Serial.print("Peso detectado: ");
  Serial.print(scale.get_units(10), 3); // 10 lecturas promediadas, 3 decimales
  Serial.print(" kg | Factor actual: ");
  Serial.println(calibration_factor);

  // Leemos el teclado del Monitor Serial
  if(Serial.available()) {
    char temp = Serial.read();
    
    // Ajustes finos o gruesos según la tecla
    if(temp == '+' || temp == 'a') calibration_factor += 100;
    else if(temp == '-' || temp == 'z') calibration_factor -= 100;
    else if(temp == 'A') calibration_factor += 1000; // Mayúscula para pasos grandes
    else if(temp == 'Z') calibration_factor -= 1000;
  }
  
  delay(250); // Pequeña pausa para no saturar el monitor
}
