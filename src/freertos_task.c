#include "freertos_tasks.h"

// ─── Create Queues ────────────────────────────────
// These are like pipes between tasks
QueueHandle_t xSensorQueue;
QueueHandle_t xLightQueue;

// ═══════════════════════════════════════════════════
// TASK 1 — SENSOR TASK
// Job: Read all sensors every 100ms
// Sends sensor data to StateMachineTask via queue
// ═══════════════════════════════════════════════════
void vSensorTask(void *pvParameters)
{
    SensorData sensors;

    while(1)
    {
        // Read sensors
        // In real STM32 these will be actual GPIO/ADC reads
        sensors.rain_detected    = 0; // GPIO_ReadPin(RAIN_PIN)
        sensors.is_night         = 1; // ADC_Read(PHOTODIODE)
        sensors.vehicle_detected = 0; // GPIO_ReadPin(ULTRASONIC)
        sensors.manual_override  = 0; // GPIO_ReadPin(MANUAL_SWITCH)

        // Send to state machine task
        // xQueueSend = put data into the pipe
        xQueueSend(xSensorQueue, &sensors, portMAX_DELAY);

        // Wait 100ms before reading again
        // This is how FreeRTOS "sleeps" a task
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

// ═══════════════════════════════════════════════════
// TASK 2 — STATE MACHINE TASK
// Job: Receive sensor data → decide state
// Sends light output to LightControlTask
// ═══════════════════════════════════════════════════
void vStateMachineTask(void *pvParameters)
{
    SensorData sensors;
    LightOutput output;
    HeadlightState current_state = STATE_DAYTIME;

    while(1)
    {
        // Wait until SensorTask sends data
        // xQueueReceive = get data from the pipe
        if(xQueueReceive(xSensorQueue, &sensors, portMAX_DELAY))
        {
            // Update state based on sensors
            current_state = update_state(current_state, sensors);

            // Get light output for this state
            output = get_light_output(current_state);

            // Send output to light control task
            xQueueSend(xLightQueue, &output, portMAX_DELAY);
        }
    }
}

// ═══════════════════════════════════════════════════
// TASK 3 — LIGHT CONTROL TASK
// Job: Receive light output → smoothly apply it
// Handles PWM fade for driver eye comfort
// ═══════════════════════════════════════════════════
void vLightControlTask(void *pvParameters)
{
    LightOutput output;
    uint8_t current_brightness = 0;

    while(1)
    {
        // Wait for light command from StateMachineTask
        if(xQueueReceive(xLightQueue, &output, portMAX_DELAY))
        {
            // Smooth fade UP
            if(current_brightness < output.led_brightness)
            {
                while(current_brightness < output.led_brightness)
                {
                    current_brightness++;
                    // TIM_SetPWM(current_brightness); ← real STM32 later
                    vTaskDelay(pdMS_TO_TICKS(10)); // 10ms per step = smooth
                }
            }
            // Smooth fade DOWN
            else if(current_brightness > output.led_brightness)
            {
                while(current_brightness > output.led_brightness)
                {
                    current_brightness--;
                    // TIM_SetPWM(current_brightness); ← real STM32 later
                    vTaskDelay(pdMS_TO_TICKS(10));
                }
            }

            // Control Halogen
            if(output.halogen_on)
            {
                // HAL_GPIO_WritePin(HALOGEN_PIN, GPIO_PIN_SET);
            }
            else
            {
                // HAL_GPIO_WritePin(HALOGEN_PIN, GPIO_PIN_RESET);
            }
        }
    }
}

// ═══════════════════════════════════════════════════
// TASK 4 — WATCHDOG TASK
// Job: Kick watchdog every 500ms
// If system hangs → watchdog resets STM32 automatically
// This is your safety net!
// ═══════════════════════════════════════════════════
void vWatchdogTask(void *pvParameters)
{
    while(1)
    {
        // Pet the watchdog — tell it system is alive
        // IWDG_Refresh(); ← real STM32 later
        
        // Wait 500ms then pet again
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

// ═══════════════════════════════════════════════════
// CREATE ALL TASKS
// Called once from main to start everything
// ═══════════════════════════════════════════════════
void createAllTasks(void)
{
    // Create queues first
    xSensorQueue = xQueueCreate(5, sizeof(SensorData));
    xLightQueue  = xQueueCreate(5, sizeof(LightOutput));

    // Create all 4 tasks
    xTaskCreate(vSensorTask,        "Sensor",   
                STACK_SIZE_SENSOR,  NULL, 
                PRIORITY_SENSOR,    NULL);

    xTaskCreate(vStateMachineTask,  "StateMachine", 
                STACK_SIZE_STATE,   NULL, 
                PRIORITY_STATE_MACHINE, NULL);

    xTaskCreate(vLightControlTask,  "LightControl", 
                STACK_SIZE_LIGHT,   NULL, 
                PRIORITY_LIGHT_CONTROL, NULL);

    xTaskCreate(vWatchdogTask,      "Watchdog", 
                STACK_SIZE_WATCHDOG, NULL, 
                PRIORITY_WATCHDOG,  NULL);

    // Start FreeRTOS scheduler
    // This hands control over to FreeRTOS
    vTaskStartScheduler();
}