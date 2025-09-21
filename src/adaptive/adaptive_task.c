/*
 * Este módulo contiene las implementaciones de las tareas de la aplicación
 * de ejemplo que se utilizarán para demostrar la funcionalidad del
 * scheduler adaptativo.
 *
 * Cada tarea representa una función diferente en una aplicación embebida
 * (ej. lectura de sensor, comunicación, logging), y están diseñadas para
 * consumir una cantidad de ciclos de CPU para simular una carga de trabajo.
 */

#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>
#include "pico/stdlib.h"
#include "adaptive/adaptive.h"


/*
 * vTaskSensor()
 * -------------------
 * Tarea de alta prioridad que simula la lectura de un sensor crítico.
 * Debe ejecutarse de manera periódica y con un bajo jitter.
 *
 * Nota: El delay se ajustará para que esta tarea se ejecute con alta
 * frecuencia, simulando una tarea crítica de tiempo real.
 */
void vTaskSensor(void *pvParameters) {
    (void)pvParameters;
    TickType_t xLastWakeTime;
    const TickType_t xFrequency = pdMS_TO_TICKS(10); // Periodo de 10ms
    
    xLastWakeTime = xTaskGetTickCount();

    while (true) {
        // Simula una pequeña carga de trabajo (ej. leer un sensor))
        // No hay un bucle largo aca para mantener el tiempo de ejecución bajo
        printf("Task: Sensor - Leyendo datos...\n");

        // Pausa la tarea hasta el siguiente periodo
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}


/*
 * vTaskUART()
 * -------------------
 * Tarea de prioridad media que simula el manejo de la comunicación
 * a través del puerto serie.
 *
 * Esta tarea consume más CPU que la del sensor para simular un
 * trabajo más pesado.
 */
void vTaskUART(void *pvParameters) 
{
    (void)pvParameters;
    TickType_t xLastWakeTime;
    const TickType_t xFrequency = pdMS_TO_TICKS(50); // Periodo de 50ms
    
    xLastWakeTime = xTaskGetTickCount();

    while (true) {
        // Simula una carga de trabajo media (p/ej procesar datos del puerto serie)
        for (volatile int i = 0; i < 20000; i++);
        printf("Task: UART - Procesando comunicacion...\n");

        // Pausa la tarea hasta el siguiente periodo
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}


/*
 * vTaskLogging()
 * --------------------
 * Tarea de baja prioridad que simula el registro de datos o el envío de
 * telemetría.
 *
 * Es la tarea que puede ver su prioridad reducida bajo una alta carga de CPU.
 * Simula una carga de trabajo pesada para estresar al sistema.
 */
void vTaskLogging(void *pvParameters) {
    (void)pvParameters;
    TickType_t xLastWakeTime;
    const TickType_t xFrequency = pdMS_TO_TICKS(500); // Periodo de 500ms
    
    xLastWakeTime = xTaskGetTickCount();

    while (true) {
        // Simula una carga de trabajo pesada (ej. escribir en una SD o enviar datos largos)
        for (volatile int i = 0; i < 50000; i++);
        printf("Task: Logging - Registrando datos...\n");

        // Pausa la tarea hasta el siguiente periodo
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}