/*
 * Archivo: adaptive_engine.c
 * -----------------------------
 * Este módulo es el "Cerebro" del scheduler adaptativo. Contiene la lógica
 * de adaptación que, basándose en las métricas del Monitor, ajusta
 * dinámicamente las prioridades de las tareas de la aplicación.
 *
 * Se implementa como una tarea de FreeRTOS de baja prioridad para no
 * interferir con las tareas críticas de la aplicación. Su función es
 * asegurar que los recursos del sistema se distribuyan de forma óptima.
 */

#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>
#include "adaptive/adaptive.h"

// Prototypes for functions in other modules (Task Manager and Monitor)
// Estas funciones se implementarán en los próximos pasos
extern TaskAttributes_t xAdaptiveTasks[];
extern size_t xTaskCount;
extern uint32_t get_cpu_load_percentage(void);
extern int32_t get_system_jitter(void);
//void vTaskMonitor(void *pvParameters);//<--- para debugg

// Nivel de prioridad para la tarea del motor de adaptación
// Debe ser bajo para que las tareas de la aplicación tengan prioridad
#define ADAPTIVE_ENGINE_TASK_PRIORITY (tskIDLE_PRIORITY + 1)

// Umbrales de adaptación
#define CPU_LOAD_HIGH_THRESHOLD 85 // Porcentaje de uso de CPU
#define CPU_LOAD_LOW_THRESHOLD  25 // Porcentaje de uso de CPU


/*
 * vTaskAdaptiveEngine()
 * -------------------------
 * Tarea de FreeRTOS que implementa la lógica de adaptación.
 * Se ejecuta periódicamente para monitorear el sistema y ajustar prioridades.
 */
void vTaskAdaptiveEngine(void *pvParameters) 
{
    (void)pvParameters;
    
    while (true) 
    {
        // La tarea se despierta cada 5 segundos para revisar el sistema
        vTaskDelay(pdMS_TO_TICKS(5000));

        // 1. Obtener métricas del Monitor
        uint32_t ulCPULoad = get_cpu_load_percentage();
        int32_t lSystemJitter = get_system_jitter();

        //Imprimir métricas para depuración -->
        printf("Motor de Adaptacion: CPU_Load=%d%%, Jitter=%ld\n", ulCPULoad, lSystemJitter);
        
        // 2. Aplicar la política de adaptación
        // Lógica de adaptación basada en la carga de la CPU
        if (ulCPULoad > CPU_LOAD_HIGH_THRESHOLD) 
        {
            printf("Sobrecarga de CPU detectada. Ajustando prioridades...\n");

            // Disminuir la prioridad de las tareas NO-críticas
            for (size_t i = 0; i < xTaskCount; i++) 
            {
                if (xAdaptiveTasks[i].eCriticidad != CRITICAL) 
                {
                    vTaskPrioritySet(xAdaptiveTasks[i].xHandle, tskIDLE_PRIORITY);//eCriticidad
                }
            }
        } else if (ulCPULoad < CPU_LOAD_LOW_THRESHOLD) 
        {
            printf("Baja carga de CPU. Restaurando prioridades...\n");
            // Restaurar las prioridades a su valor original
            for (size_t i = 0; i < xTaskCount; i++) 
            {
                vTaskPrioritySet(xAdaptiveTasks[i].xHandle, xAdaptiveTasks[i].uxOriginalPriority);
            }
        }
    }
}


/*
 * init_adaptive_scheduler()
 * --------------------------
 * Función para inicializar el scheduler adaptativo.
 * Crea la tarea del motor de adaptación y la tarea del monitor.
 * Es la única función de este módulo que se llama desde main.c.
 */
void init_adaptive_scheduler(void)
{
    xTaskCreate(vTaskAdaptiveEngine,
                "AdaptiveEngine",
                configMINIMAL_STACK_SIZE,
                NULL,
                ADAPTIVE_ENGINE_TASK_PRIORITY,
                NULL);
    
    // acá también se crea la tarea del monitor
    xTaskCreate(vTaskMonitor,
                "Monitor",
                configMINIMAL_STACK_SIZE,
                NULL,
                tskIDLE_PRIORITY,
                NULL);
}