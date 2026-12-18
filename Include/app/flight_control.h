#ifndef FC_FLIGHT_CONTROL_H
#define FC_FLIGHT_CONTROL_H

#include <stdbool.h>
#include "fc_types.h"

void fc_filter_init(fc_attitude_t *attitude);
void fc_filter_update(fc_attitude_t *attitude, const fc_imu_sample_t *sample,
                     float dt_s, float alpha);

void fc_pid_init(fc_pid_t *pid, float kp, float ki, float kd,
                 float out_min, float out_max);
float fc_pid_update(fc_pid_t *pid, float setpoint, float measurement, float dt_s);

typedef struct {
    fc_state_t state;
    uint32_t calibration_ticks;
} fc_state_machine_t;

void fc_state_init(fc_state_machine_t *sm);
void fc_state_calibrate(fc_state_machine_t *sm);
void fc_state_activate(fc_state_machine_t *sm);
void fc_state_fault(fc_state_machine_t *sm);
void fc_state_disarm(fc_state_machine_t *sm);
bool fc_state_is_active(const fc_state_machine_t *sm);
bool fc_scheduler_due(uint32_t now_us);

#endif
