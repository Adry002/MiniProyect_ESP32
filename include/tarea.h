#ifndef TAREA_H
#define TAREA_H

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// ===== DEFINICIONES DE TAREAS =====
#define TASK_STACK_SIZE 4096
#define TASK_PRIORITY_CONTROL 2
#define TASK_PRIORITY_SENSOR 1
#define TASK_PRIORITY_COMM 1

// ===== ESTADOS FMS =====
typedef enum {
  FMS_IDLE,
  FMS_RUNNING,
  FMS_ERROR,
  FMS_STOP
} FMSState;

// ===== ESTRUCTURA FMS =====
typedef struct {
  FMSState state;
  bool initialized;
  uint32_t lastUpdateTime;
} FMSData;

// ===== VARIABLES GLOBALES =====
extern FMSData fmsData;

// ===== PROTOTIPOS DE TAREAS =====
void controlTask(void *pvParameters);
void sensorsTask(void *pvParameters);
void commTask(void *pvParameters);

// ===== FUNCIÓN PARA CREAR TAREAS =====
void crearTareas();

// ===== PROTOTIPOS DE FUNCIONES FMS =====
void initFMS();
void updateFMS();
void setFMSState(FMSState newState);
FMSState getFMSState();

#endif
