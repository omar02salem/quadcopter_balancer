#include "app/flight_control.h"
#include "fc_config.h"
#include <math.h>

void fc_filter_init(fc_attitude_t *attitude)
{
    if (attitude == 0) return;
    attitude->roll_rad = 0.0f;
    attitude->pitch_rad = 0.0f;
}

void fc_filter_update(fc_attitude_t *attitude, const fc_imu_sample_t *sample,
                     float dt_s, float alpha)
{
    if (attitude == 0 || sample == 0 || dt_s <= 0.0f) return;
    if (!(alpha >= 0.0f) || !(alpha <= 1.0f)) alpha = FC_COMP_FILTER_ALPHA;

    float roll_accel = atan2f(sample->accel_y_g, sample->accel_z_g);
    float pitch_accel = atan2f(-sample->accel_x_g,
                               sqrtf(sample->accel_y_g * sample->accel_y_g +
                                     sample->accel_z_g * sample->accel_z_g));

    attitude->roll_rad = alpha * (attitude->roll_rad +
                                  sample->gyro_x_rad_s * dt_s) +
                         (1.0f - alpha) * roll_accel;
    attitude->pitch_rad = alpha * (attitude->pitch_rad +
                                   sample->gyro_y_rad_s * dt_s) +
                         (1.0f - alpha) * pitch_accel;
}
