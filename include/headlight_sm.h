#ifndef HEADLIGHT_SM_H
#define HEADLIGHT_SM_H

#include <stdint.h>

// ─── System States ───────────────────────────────
typedef enum {
    STATE_DAYTIME,
    STATE_NIGHTTIME_CLEAR,
    STATE_NIGHTTIME_VEHICLE,
    STATE_RAIN_FOG,
    STATE_MANUAL
} HeadlightState;

// ─── Sensor Inputs ───────────────────────────────
typedef struct {
    uint8_t rain_detected;      // 1 = rain/fog
    uint8_t is_night;           // 1 = dark outside
    uint8_t vehicle_detected;   // 1 = opposite vehicle
    uint8_t manual_override;    // 1 = manual mode
} SensorData;

// ─── Light Outputs ───────────────────────────────
typedef struct {
    uint8_t halogen_on;         // 1 = ON
    uint8_t led_brightness;     // 0-100 (PWM%)
} LightOutput;

// ─── Function Declarations ───────────────────────
HeadlightState update_state(HeadlightState current, SensorData sensors);
LightOutput get_light_output(HeadlightState state);

#endif 