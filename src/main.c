#include "headlight_sm.h"

// ─── Simulated Sensor Readings ────────────────────
// Later these will read from real hardware
// For now we test with dummy values
SensorData read_sensors(void)
{
    SensorData sensors;

    // 🔧 CHANGE THESE VALUES TO TEST DIFFERENT STATES
    sensors.rain_detected    = 0;  // 1 = rain
    sensors.is_night         = 1;  // 1 = night
    sensors.vehicle_detected = 1;  // 1 = vehicle ahead
    sensors.manual_override  = 0;  // 1 = manual

    return sensors;
}

// ─── Smooth PWM Transition ────────────────────────
// Gradually changes brightness for driver comfort
void smooth_transition(uint8_t current_brightness,
                       uint8_t target_brightness)
{
    if (current_brightness < target_brightness) {
        // Fade IN
        for (int i = current_brightness; i <= target_brightness; i++) {
            // set_pwm(i); ← real hardware call later
            // HAL_Delay(10); ← 10ms per step = smooth
        }
    } else {
        // Fade OUT
        for (int i = current_brightness; i >= target_brightness; i--) {
            // set_pwm(i);
            // HAL_Delay(10);
        }
    }
}

// ─── Main Loop ────────────────────────────────────
int main(void)
{
    HeadlightState current_state = STATE_DAYTIME;
    uint8_t current_brightness   = 0;

    while (1)
    {
        // 1. Read sensors
        SensorData sensors = read_sensors();

        // 2. Update state
        current_state = update_state(current_state, sensors);

        // 3. Get light output
        LightOutput output = get_light_output(current_state);

        // 4. Apply smooth transition
        smooth_transition(current_brightness,
                         output.led_brightness);

        current_brightness = output.led_brightness;

        // 5. Control halogen
        // set_halogen(output.halogen_on); ← real hardware later
    }

    return 0;
}