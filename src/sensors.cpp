#include "fms.h"
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>




bool infSensor[8] = {false, false, false, false, false, false, false, false};
byte pinSensor[8] = {34, 35, 32, 33, 15,2,4,16};

// ===============================
// INICIALIZACIÓN DE SENSORES
// ===============================

void sensorsUpdate() {
  for(int i = 0; i < 8; i++) {
    infSensor[i] = digitalRead(pinSensor[i]) == HIGH ? true : false;//Modifica la linea de sensores
  }
}
void setupInfr() {
  for(int i = 0; i < 8; i++) {
    pinMode(pinSensor[i], INPUT);
  }
}
