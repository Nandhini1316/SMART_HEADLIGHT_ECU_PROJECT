#ifndef FREERTOS_TASKS_H
#define FREERTOS_TASKS_H

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "headlight_sm.h"

// ─── Task Priorities ──────────────────────────────
// Higher number = higher priority
#define PRIORITY_WATCHDOG        1
#define PRIORITY_LIGHT_CONTROL   2
#define PRIORITY_STATE_MACHINE   3
#define PRIORITY_SENSOR          3

// ─── Task Stack Sizes ─────────────────────────────
#define STACK_SIZE_SENSOR        128
#define STACK_SIZE_STATE         128
#define STACK_SIZE_LIGHT         128
#define STACK_SIZE_WATCHDOG      64

// ─── Shared Queue ─────────────────────────────────
// Tasks communicate through this queue
// SensorTask → sends SensorData
// StateMachineTask → receives it
extern QueueHandle_t xSensorQueue;
extern QueueHandle_t xLightQueue;

// ─── Task Declarations ────────────────────────────
void vSensorTask(void *pvParameters);
void vStateMachineTask(void *pvParameters);
void vLightControlTask(void *pvParameters);
void vWatchdogTask(void *pvParameters);

// ─── Task Init ────────────────────────────────────
void createAllTasks(void);

#endif