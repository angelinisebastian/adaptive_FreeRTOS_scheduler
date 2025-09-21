//---------------------------------------------------------------------------------------------//
// Este archivo es la API públcia. Acá se define la interfaz que otros desarrolladores usarán. 
// Oculta la complejidad interna y expone solo lo necesario.
//
//-->En este archivo contien lo siguienet:
// *La enumeración para los niveles de criticidad (CRITICAL, MEDIUM, LOW).
// *La estructura para los atributos de una tarea adaptativa (AdaptiveTaskAttributes_t).
// *La declaración de la función wrapper, xAdaptiveTaskCreate(), que los desarrolladores usarán para crear sus tareas.
// *La declaración de la función de inicialización del sistema adaptativo.
//---------------------------------------------------------------------------------------------//

#ifndef ADAPTIVE_SCHEDULER_H
#define ADAPTIVE_SCHEDULER_H

#include "FreeRTOS.h"
#include "task.h"


// Enumera los niveles de criticidad
typedef enum {
    CRITICAL = 1,
    MEDIUM = 2,
    LOW = 3
} TaskCriticidad_t;

// Estructura para almacenar los atributos de una tarea
typedef struct {
    TaskHandle_t xHandle;
    TickType_t xDeadline;
    TaskCriticidad_t eCriticidad;
    UBaseType_t uxOriginalPriority;
    // Otros atributos como el período, el tiempo de ejecución promedio, etc.
} TaskAttributes_t;

BaseType_t xAdaptiveTaskCreate(
    TaskFunction_t pxTaskCode,
    const char * const pcName,
    const configSTACK_DEPTH_TYPE usStackDepth,
    void * const pvParameters,
    UBaseType_t uxPriority,
    TaskHandle_t * const pxCreatedTask,
    TaskCriticidad_t eCriticidad
);

// Prototipos de las funciones públicas
void init_adaptive_scheduler();

// Se ueden agregar otras funciones que se necesiten
 //void register_task_with_scheduler(TaskAttributes_t *pxTaskAttributes);

// Declara la tarea del monitor
void vTaskMonitor(void *pvParameters);

#endif // ADAPTIVE_SCHEDULER_H