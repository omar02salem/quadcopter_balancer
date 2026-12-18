#ifndef ACTUATOR_PWM_ESC_STUB_H
#define ACTUATOR_PWM_ESC_STUB_H

/* RESERVED: PWM/ESC hardware output is intentionally inactive.
 * Implement these functions only after ESC protocol, PWM clocks, and failsafes
 * are verified for the target hardware.
 */
void actuator_pwm_esc_stub_init(void);
void actuator_pwm_esc_stub_disarm(void);

#endif
