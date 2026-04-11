#include "headlight_sm.h"

// ─── State Transition Logic ───────────────────────
HeadlightState update_state(HeadlightState current, SensorData sensors)
{
    // Manual mode always takes over first
    if (sensors.manual_override) {
        return STATE_MANUAL;
    }

    // Rain/Fog highest priority
    if (sensors.rain_detected) {
        return STATE_RAIN_FOG;
    }

    // Daytime - no lights needed
    if (!sensors.is_night) {
        return STATE_DAYTIME;
    }

    // Nighttime - vehicle detected
    if (sensors.is_night && sensors.vehicle_detected) {
        return STATE_NIGHTTIME_VEHICLE;
    }

    // Nighttime - clear road
    if (sensors.is_night && !sensors.vehicle_detected) {
        return STATE_NIGHTTIME_CLEAR;
    }

    // Default - keep current state
    return current;
}

// ─── Light Output Logic ───────────────────────────
LightOutput get_light_output(HeadlightState state)
{
    LightOutput output = {0, 0};

    switch (state)
    {
        case STATE_DAYTIME:
            output.halogen_on     = 0;
            output.led_brightness = 0;
            break;

        case STATE_NIGHTTIME_CLEAR:
            output.halogen_on     = 0;
            output.led_brightness = 100;  // Full brightness
            break;

        case STATE_NIGHTTIME_VEHICLE:
            output.halogen_on     = 0;
            output.led_brightness = 30;   // Dimmed for driver comfort
            break;

        case STATE_RAIN_FOG:
            output.halogen_on     = 1;    // Halogen ON
            output.led_brightness = 20;   // LED dim
            break;

        case STATE_MANUAL:
            // Driver controls directly
            // Handled separately in main
            output.halogen_on     = 0;
            output.led_brightness = 50;
            break;
    }

    return output;
}