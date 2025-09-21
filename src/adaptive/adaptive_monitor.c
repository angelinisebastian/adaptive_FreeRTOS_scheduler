/*
 * Este módulo es el "Monitor" del scheduler adaptativo. Su propósito es medir
 * métricas clave del sistema. Las métricas que se miden son:
 *
 * 1. Uso de CPU: Calculado a partir de los "hooks" del planificador, lo que
 * permite una medición continua y más granular (hace el sistema
 * más preciso. En un primer momento lo había hecho periódico)
 * 2. Jitter: Se mide la variabilidad del sistema en la ejecución del
 * procesador, lo que es un indicador de la carga general.
 *
 * Se usan los "hooks" del planificador de FreeRTOS para un muestreo más
 * eficiente y menos invasivo.
 */

#include "FreeRTOS.h"
#include "task.h"
#include "pico/stdlib.h"
#include <stdio.h>

// Variables para el cálculo del uso de CPU
static volatile uint32_t ulIdleHookCounter = 0;
static volatile TickType_t ulTotalTicks = 0;

// Variables para el cálculo del Jitter del sistema
static volatile TickType_t ulLastSystemTickTime = 0;
static volatile int32_t lSystemJitter = 0;

/*
 * vApplicationIdleHook()
 * ----------------------
 * Esta función es un "hook" de FreeRTOS que se ejecuta cuando el planificador
 * no tiene tareas listas para correr. Sirve para medir el tiempo de inactividad
 * del CPU.
 */
void vApplicationIdleHook(void) {
    ulIdleHookCounter++;
}

/*
 * vApplicationTickHook()
 * ----------------------
 * Esta función se llama en cada "tick" del planificador, es perfecta para
 * medir el tiempo total transcurrido. También se usa para un cálculo
 * aproximado del jitter del sistema.
 */
void vApplicationTickHook(void)
{
    ulTotalTicks++;
    TickType_t ulCurrentTime = xTaskGetTickCount();
    if (ulLastSystemTickTime != 0) {
        // La diferencia entre ticks consecutivos debería ser 1.
        lSystemJitter = ulCurrentTime - ulLastSystemTickTime - 1;
    }
    ulLastSystemTickTime = ulCurrentTime;
}

/*
 * get_cpu_load_percentage()
 * -------------------------
 * Función pública que permite a otros módulos acceder al uso de la CPU.
 * El cálculo se hace de manera eficiente, sin necesidad de una tarea
 * de monitoreo separada.
 */
uint32_t get_cpu_load_percentage() 
{
    uint32_t ulUsedTicks = ulTotalTicks - ulIdleHookCounter;
    if (ulTotalTicks > 0) {
        return (ulUsedTicks * 100) / ulTotalTicks;
    }
    return 0;
}

/*
 * get_system_jitter()
 * -------------------
 * Función pública que permite a otros módulos acceder al jitter del sistema.
 */
int32_t get_system_jitter() 
{
    return lSystemJitter;
}

/*
 * vTaskMonitor()
 * -------------------
 * Tarea de FreeRTOS que se utiliza para reportar las métricas
 * del sistema. No realiza los cálculos, solo lee los valores
 * que se obtienen de los "hooks" y los imprime.
 * Es una tarea para debuggear
 */
void vTaskMonitor(void *pvParameters)
{
    (void)pvParameters;

    while (true) {
        // Pausa la tarea por 1 segundo
        vTaskDelay(pdMS_TO_TICKS(1000));
        
        // Lee los valores y los imprime para depuración
        uint32_t cpu_load = get_cpu_load_percentage();
        int32_t jitter = get_system_jitter();

        printf("Monitor: CPU Load = %lu%%, Jitter = %ld\n", cpu_load, jitter);
    }
}