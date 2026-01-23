#ifndef FMS_H
#define FMS_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>





#define IN1_RIGHT   12
#define IN2_RIGHT   13
#define IN1_LEFT  18
#define IN2_LEFT  19

#define ENA_LEFT    27  // PWM ESP32
#define ENB_RIGHT   26

// PWM ESP32
#define PWM_FREQ 2000
#define PWM_RES  8   // 0–255

#define CH_M1_L 0
#define CH_M1_R 1
#define CH_M2_L 2
#define CH_M2_R 3


#define GYRO_THRESHOLD 15.0f



// ----- Estados FMS -----
typedef struct {
  bool isActive;
  bool isLine;
  bool isManual;
  bool isGyro;
  bool isConecting;
}FMSFlagsState;

typedef struct {
  float ax;
  float ay;
  float az;
  float gx;
  float gy;
  float gz;
}MPUSensor;



extern FMSFlagsState fmsFlagsState;
extern MPUSensor mpuSensor;
extern bool infSensor[8];
extern float gyroX;
extern float gyroY;
extern byte pinSensor[8];

extern int dir;

// ----- Prototipos de funciones FMS -----
void initFMS(FMSFlagsState* flags);
void updateFMS(FMSFlagsState* flags);
void reconnectMQTT();
void wifiTask(void *pvParameters);
void initMotors();
void stopMotors();
void sensorsInit();
void sensorsUpdate(); 
void setupInfr();
#endif
