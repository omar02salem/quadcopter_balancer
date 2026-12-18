#ifndef FC_TYPES_H
#define FC_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/* High-level flight controller operating states */
typedef enum {
    FC_STATE_INIT = 0,
    FC_STATE_CALIBRATING,
    FC_STATE_ACTIVE,
    FC_STATE_FAULT
} fc_state_t;

/* 3-axis IMU sample: acceleration in g, angular velocity in rad/s */
typedef struct {
    float accel_x_g;
    float accel_y_g;
    float accel_z_g;
    float gyro_x_rad_s;
    float gyro_y_rad_s;
    float gyro_z_rad_s;
    float mag_x_gauss;
    float mag_y_gauss;
    float mag_z_gauss;
} fc_imu_sample_t;

/* Estimated attitude angles in radians */
typedef struct {
    float roll_rad;
    float pitch_rad;
} fc_attitude_t;

/* Single-axis PID controller parameters and internal state */
typedef struct {
    float kp;
    float ki;
    float kd;
    float integral;
    float prev_measurement;
    float out_min;
    float out_max;
} fc_pid_t;

/* Normalized balancing commands for LED output in [0.0, 1.0] */
typedef struct {
    float roll_cmd;
    float pitch_cmd;
} fc_led_cmd_t;

#endif /* FC_TYPES_H */