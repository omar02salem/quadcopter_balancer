#include "app/flight_control.h"

void fc_state_init(fc_state_machine_t *sm)
{
    if (sm == 0) return;
    sm->state = FC_STATE_INIT;
    sm->calibration_ticks = 0U;
}

void fc_state_calibrate(fc_state_machine_t *sm)
{
    if (sm == 0) return;
    sm->state = FC_STATE_CALIBRATING;
    sm->calibration_ticks = 0U;
}

void fc_state_activate(fc_state_machine_t *sm)
{
    if (sm == 0) return;
    sm->state = FC_STATE_ACTIVE;
}

void fc_state_fault(fc_state_machine_t *sm)
{
    if (sm == 0) return;
    sm->state = FC_STATE_FAULT;
}

void fc_state_disarm(fc_state_machine_t *sm)
{
    if (sm == 0) return;
    sm->state = FC_STATE_FAULT;
}

bool fc_state_is_active(const fc_state_machine_t *sm)
{
    return sm != 0 && sm->state == FC_STATE_ACTIVE;
}

static uint32_t s_scheduler_last_us;

bool fc_scheduler_due(uint32_t now_us)
{
    if ((uint32_t)(now_us - s_scheduler_last_us) >= 2000U) {
        s_scheduler_last_us = now_us;
        return true;
    }
    return false;
}
