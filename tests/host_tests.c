#include <assert.h>
#include <math.h>
#include "app/flight_control.h"

static void test_pid(void)
{
    fc_pid_t pid;
    fc_pid_init(&pid, 2.0f, 1.0f, 0.0f, -1.0f, 1.0f);
    fc_pid_update(&pid, 0.0f, 0.5f, 0.002f);
    for (int i = 0; i < 100; ++i) {
        fc_pid_update(&pid, 0.0f, 0.5f, 0.002f);
    }
    assert(pid.integral <= pid.out_max && pid.integral >= pid.out_min);
}

static void test_filter(void)
{
    fc_attitude_t attitude;
    fc_imu_sample_t sample = {0};
    fc_filter_init(&attitude);
    sample.accel_z_g = 1.0f;
    fc_filter_update(&attitude, &sample, 0.002f, 0.98f);
    assert(fabsf(attitude.roll_rad) < 0.0001f);
    assert(fabsf(attitude.pitch_rad) < 0.0001f);
}

static void test_state_machine(void)
{
    fc_state_machine_t sm;
    fc_state_init(&sm);
    assert(sm.state == FC_STATE_INIT);
    fc_state_calibrate(&sm);
    assert(sm.state == FC_STATE_CALIBRATING);
    fc_state_activate(&sm);
    assert(fc_state_is_active(&sm));
    fc_state_fault(&sm);
    assert(!fc_state_is_active(&sm));
}

int main(void)
{
    test_pid();
    test_filter();
    test_state_machine();
    return 0;
}
