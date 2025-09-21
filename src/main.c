/*
 * Archivo: main.c
 * ----------------------------
 * Este es el archivo principal de la aplicación. Su función es inicializar
 * el hardware del microcontrolador y, lo más importante, crear y arrancar
 * todas las tareas que forman parte de la aplicación.
 *
 * Utiliza la API de tu scheduler adaptativo para crear las tareas, lo que
 * permite que estas sean gestionadas de manera dinámica por el sistema.
 */

#include <stdio.h>
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"
#include "adaptive.h" // Incluye la API del propio proyecto
#include "adaptive_task.h" // Incluye las tareas de ejemplo



/*
 * main()
 * ----------------------------
 * La función principal del programa.
 */
int main(void) 
{
    // Inicializa todos los periféricos estándar de la Raspberry Pi Pico
    stdio_init_all();
    
    // Un mensaje de bienvenida para saber que el programa arrancó
    printf("Iniciando scheduler adaptativo...\n");

    // Crea las tareas de la aplicación utilizando mi API (xAdaptiveTaskCreate)
    // Se les asigna una prioridad inicial y un nivel de criticidad
    //
    // Tarea del Sensor: Crítica, prioridad 3 (prioridad de FreeRTOS)
    xAdaptiveTaskCreate(vTaskSensor, "Sensor", configMINIMAL_STACK_SIZE, NULL, 3, NULL, CRITICAL);

    // Tarea de UART: Prioridad media, prioridad 2
    xAdaptiveTaskCreate(vTaskUART, "UART", configMINIMAL_STACK_SIZE, NULL, 2, NULL, MEDIUM);
    
    // Tarea de Logging: Baja prioridad, prioridad 1
    xAdaptiveTaskCreate(vTaskLogging, "Logging", configMINIMAL_STACK_SIZE, NULL, 1, NULL, LOW);
    
    // Inicia el scheduler adaptativo, que a su vez crea las tareas del Monitor y Engine
    init_adaptive_scheduler();

    // Arranca el planificador de FreeRTOS.
    // A partir de aquí, el control pasa al scheduler.
    vTaskStartScheduler();

    // El programa nunca debería llegar a este punto a menos que haya un error
    // en la memoria o no haya suficientes recursos para el scheduler.
    while(1) {
        // En caso de error, el programa se quedará en este bucle
    }

    return 0;
}