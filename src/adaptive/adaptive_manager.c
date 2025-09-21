/*
 * Este módulo es el "Task Manager" del sistema. Su propósito es gestionar
 * la lista de todas las tareas adaptativas de la aplicación, incluyendo sus
 * atributos (criticidad, prioridad, etc.).
 *
 * También implementa la función "wrapper" xAdaptiveTaskCreate(), que los
 * desarrolladores usarán para crear tareas que serán monitoreadas por el
 * scheduler adaptativo.
 */

#include "FreeRTOS.h"
#include "task.h"
#include "adaptive/adaptive.h"

// Tamaño máximo del array de tareas. Debe ser ajustado según la necesidad.
#define MAX_ADAPTIVE_TASKS 10

// El array que almacena los atributos de las tareas
// Esta es la DEFINICION, no solo la declaracion "extern".
TaskAttributes_t xAdaptiveTasks[MAX_ADAPTIVE_TASKS];

// Un contador para saber cuántas tareas se han creado
size_t xTaskCount = 0;


/*
 * xAdaptiveTaskCreate()
 * ---------------------
 * Esta es una función "wrapper" que crea una tarea de FreeRTOS y, además,
 * almacena los atributos de esa tarea en nuestro Task Manager.
 */
BaseType_t xAdaptiveTaskCreate(
    TaskFunction_t pxTaskCode,
    const char * const pcName,
    const configSTACK_DEPTH_TYPE usStackDepth,
    void * const pvParameters,
    UBaseType_t uxPriority,
    TaskHandle_t * const pxCreatedTask,
    TaskCriticidad_t eCriticidad) {

    // Verificamos que no se exceda el número máximo de tareas
    if (xTaskCount >= MAX_ADAPTIVE_TASKS) {
        return pdFAIL;
    }

    // Almacenamos los atributos de la tarea en nuestro array
    xAdaptiveTasks[xTaskCount].eCriticidad = eCriticidad;
    xAdaptiveTasks[xTaskCount].uxOriginalPriority = uxPriority;

    // Llamamos a la función original de FreeRTOS para crear la tarea
    BaseType_t xResult = xTaskCreate(
        pxTaskCode,
        pcName,
        usStackDepth,
        pvParameters,
        uxPriority,
        &xAdaptiveTasks[xTaskCount].xHandle);

    if (xResult == pdPASS) {
        xTaskCount++; // Solo incrementamos si la creación fue exitosa
    }

    // Devolvemos el handle de la tarea si el puntero no es nulo
    if (pxCreatedTask != NULL) {
        *pxCreatedTask = xAdaptiveTasks[xTaskCount - 1].xHandle;
    }

    return xResult;
}