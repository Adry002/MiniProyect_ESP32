#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "fms.h"


LiquidCrystal_I2C lcd(0x27, 16, 2);  // Ajusta la dirección si tu LCD es diferente

// ----- Prototipos de tareas -----
void controlTask(void *pvParameters);
void sensorsTask(void *pvParameters);
void commTask(void *pvParameters);
void lcdTask(void *pvParameters);

void setup() {
  Serial.begin(9600);
  delay(500);
  Serial.println("=== Iniciando ESP32 y tareas ===");

  // ----- Crear tareas -----
  
  // Control en Core 0
  xTaskCreatePinnedToCore(
    controlTask,   // función de la tarea
    "ControlTask", // nombre
    4096,          // tamaño de stack (bytes)
    NULL,          // parámetro
    2,             // prioridad
    NULL,          // handle
    0              // core 0
  );

  // Sensores en Core 1
  xTaskCreatePinnedToCore(
    sensorsTask,
    "SensorsTask",
    4096,
    NULL,
    1,
    NULL,
    1 // core 1
  );

  // Comunicación en Core 1
  xTaskCreatePinnedToCore(
    commTask,
    "CommTask",
    4096,
    &fmsFlagsState,
    1,
    NULL,
    1 // core 1
  );
    xTaskCreatePinnedToCore(
    lcdTask,
    "lcdTask",
    4096,
    NULL,
    1,
    NULL,
    1 // core 1
  );
  
  // ----------------- LCD I2C -----------------
  
  Wire.begin(21, 22);   // Iniciamos comunicacion SPI
  lcd.init(); 
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Inciando.....");

  //-----Se inicializan los flags FMS-----
  initFMS(&fmsFlagsState);

  initMotors();
  setupInfr();

  //stopMotors();
}

void loop() {
  // loop vacío, todo se maneja con tareas
  vTaskDelay(portMAX_DELAY);
}

// ----- IMPLEMENTACIÓN DE LAS TAREAxS -----
void lcdTask(void *pvParameters) {
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(500)); // medio segundo
    if(fmsFlagsState.isConecting) {
        if(fmsFlagsState.isManual) {
          lcd.setCursor(0, 0);
          lcd.print("Modo Manual");
        } else if(fmsFlagsState.isLine) {
          lcd.setCursor(0, 0);
          lcd.print("Modo Linea");

        } else if(fmsFlagsState.isGyro) {
          lcd.setCursor(0, 0);
          lcd.print("Modo giro");
        }else{
          lcd.setCursor(0, 0);
          lcd.print("Modo giro");
        }
  } else {
        lcd.setCursor(0, 0);
        lcd.print("Conectando...");
        Serial.print("Esta conectado?: ");
        Serial.println(fmsFlagsState.isConecting);
    }
  }
}
void controlTask(void *pvParameters) {
  for (;;) {
    updateFMS(&fmsFlagsState);
    vTaskDelay(pdMS_TO_TICKS(100)); // 1 segundo
  }

}

void sensorsTask(void *pvParameters) {
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(10)); // 1 segundo
    sensorsUpdate();
  }
}

void commTask(void *pvParameters) {
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(10)); // 1 segundo
    wifiTask(&fmsFlagsState);

  }
}
