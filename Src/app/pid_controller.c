#include "app/flight_control.h"

static float clampf(float value, float minimum, float maximum)
{
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}

void fc_pid_init(fc_pid_t *pid, float kp, float ki, float kd,
                 float out_min, float out_max)
{
    if (pid == 0) return;
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->integral = 0.0f;
    pid->prev_measurement = 0.0f;
    pid->out_min = out_min;
    pid->out_max = out_max;
}

float fc_pid_update(fc_pid_t *pid, float setpoint, float measurement, float dt_s)
{
    if (pid == 0 || dt_s <= 0.0f) return 0.0f;

    float error = setpoint - measurement;
    float unclamped_integral = pid->integral + error * dt_s;
    float unclamped_output = pid->kp * error +
                             pid->ki * unclamped_integral -
                             pid->kd * ((measurement - pid->prev_measurement) / dt_s);
    float output = clampf(unclamped_output, pid->out_min, pid->out_max);

    if (unclamped_output == output) {
        pid->integral = unclamped_integral;
    } else {
        float limited_integral = clampf(unclamped_integral, pid->out_min, pid->out_max);
        pid->integral = limited_integral;
        output = clampf(pid->kp * error + pid->ki * pid->integral -
                        pid->kd * ((measurement - pid->prev_measurement) / dt_s),
                        pid->out_min, pid->out_max);
    }
    pid->prev_measurement = measurement;
    return output;
}
