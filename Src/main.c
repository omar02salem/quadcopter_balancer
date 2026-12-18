#include "app/flight_control.h"
#include "app/imu_drivers.h"
#include "fc_config.h"
#include "interfaces/actuator_out.h"
#include "interfaces/timer_tick.h"

#define CALIBRATION_SAMPLES 500U

int main(void)
{
    timer_tick_init();
    actuator_out_init();

    fc_state_machine_t state_machine;
    fc_attitude_t attitude;
    fc_imu_sample_t imu;
    fc_pid_t roll_pid;
    fc_pid_t pitch_pid;

    fc_state_init(&state_machine);
    fc_filter_init(&attitude);
    fc_pid_init(&roll_pid, 1.0f, 0.25f, 0.05f,
                FC_PID_OUT_MIN, FC_PID_OUT_MAX);
    fc_pid_init(&pitch_pid, 1.0f, 0.25f, 0.05f,
                FC_PID_OUT_MIN, FC_PID_OUT_MAX);

    imu_status_t gyro_status = l3gd20_init();
    imu_status_t accel_status = lsm303dlhc_init();
    if (gyro_status != IMU_OK || accel_status != IMU_OK) {
        fc_state_disarm(&state_machine);
    } else {
        fc_state_calibrate(&state_machine);
    }

    for (;;) {
        uint32_t now_us = timer_tick_get_us();
        if (!fc_scheduler_due(now_us)) continue;

        if (state_machine.state == FC_STATE_FAULT) {
            float disarmed[ACTUATOR_MOTOR_COUNT] = {0.0f, 0.0f, 0.0f, 0.0f};
            actuator_out_set_motors(disarmed);
            continue;
        }

        if (!l3gd20_read(&imu) || !lsm303dlhc_read(&imu)) {
            fc_state_disarm(&state_machine);
            continue;
        }

        fc_filter_update(&attitude, &imu, FC_NOMINAL_DT_S,
                         FC_COMP_FILTER_ALPHA);

        if (state_machine.state == FC_STATE_CALIBRATING) {
            state_machine.calibration_ticks++;
            if (state_machine.calibration_ticks >= CALIBRATION_SAMPLES) {
                fc_state_activate(&state_machine);
            }
            continue;
        }

        if (state_machine.state == FC_STATE_ACTIVE) {
            float roll_command = fc_pid_update(&roll_pid, 0.0f,
                                               attitude.roll_rad,
                                               FC_NOMINAL_DT_S);
            float pitch_command = fc_pid_update(&pitch_pid, 0.0f,
                                                attitude.pitch_rad,
                                                FC_NOMINAL_DT_S);

            float thrust[ACTUATOR_MOTOR_COUNT] = {
                [MOTOR_FRONT] = 0.5f - pitch_command * 0.5f,
                [MOTOR_RIGHT] = 0.5f + roll_command * 0.5f,
                [MOTOR_BACK]  = 0.5f + pitch_command * 0.5f,
                [MOTOR_LEFT]  = 0.5f - roll_command * 0.5f
            };
            for (uint32_t i = 0U; i < ACTUATOR_MOTOR_COUNT; ++i) {
                if (thrust[i] < FC_LED_BRIGHTNESS_MIN) thrust[i] = FC_LED_BRIGHTNESS_MIN;
                if (thrust[i] > FC_LED_BRIGHTNESS_MAX) thrust[i] = FC_LED_BRIGHTNESS_MAX;
            }
            actuator_out_set_motors(thrust);
        }
    }
}