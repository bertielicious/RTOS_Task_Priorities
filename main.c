#include <stdio.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"


// Logging tag
static const char *TAG = "Isla";


/*
 * Define the strings that will be passed to the tasks.
 *
 * These strings have static storage duration, meaning
 * they remain available throughout the program.
 */
static const char *pcTextForTask1 = "Task 1 is running";
static const char *pcTextForTask2 = "Task 2 is running";


/*
 * Function prototype.
 *
 * Both FreeRTOS tasks will execute this same function.
 */
void vTaskFunction(void *pvParameters);


/*
 * Task function.
 *
 * pvParameters is a pointer to the parameter passed
 * when the task was created.
 */
void vTaskFunction(void *pvParameters)
{
    // Convert the task parameter into a string pointer.
    const char *pcTaskName = (const char *)pvParameters;

    // Tasks normally contain an infinite loop.
    while (1)
    {
        // Print the string passed to this task.
        ESP_LOGI(TAG, "%s", pcTaskName);

        // Delay this task for 1000 milliseconds.
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}


/*
 * Main application entry point.
 *
 * ESP-IDF has already started the FreeRTOS scheduler.
 */
void app_main(void)
{
    /*
     * Create Task 1.
     *
     * Priority = 1
     */
    xTaskCreate(
        vTaskFunction,          // Task function
        "Task 1",               // Task name
        2048,                   // Stack size in bytes
        (void *)pcTextForTask1, // Parameter passed to task
        1,                      // Task priority
        NULL                    // Task handle
    );


    /*
     * Create Task 2.
     *
     * Priority = 2
     */
    xTaskCreate(
        vTaskFunction,          // Task function
        "Task 2",               // Task name
        2048,                   // Stack size in bytes
        (void *)pcTextForTask2, // Parameter passed to task
        2,                      // Task priority
        NULL                    // Task handle
    );
}