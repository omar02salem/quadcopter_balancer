#include "interfaces/actuator_pwm_esc_stub.h"

/* INACTIVE STUB: no timers, GPIO alternate functions, PWM, or ESC signals
 * are configured. The LED backend remains the only implemented actuator output.
 */
void actuator_pwm_esc_stub_init(void)
{
}

void actuator_pwm_esc_stub_disarm(void)
{
}
