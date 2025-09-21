/*
 * Este archivo contiene las declaraciones públicas de las tareas de la
 * aplicación de ejemplo. Esto permite que otras partes del programa,
 * como main.c, puedan crear estas tareas.
 */

#ifndef ADAPTIVE_TASKS_H
#define ADAPTIVE_TASKS_H

#include "FreeRTOS.h"
#include "task.h"

// Declaraciones de las funciones de las tareas de la aplicación
void vTaskSensor(void *pvParameters);
void vTaskUART(void *pvParameters);
void vTaskLogging(void *pvParameters);

#endif // ADAPTIVE_TASKS_H