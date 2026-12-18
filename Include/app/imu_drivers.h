#ifndef FC_IMU_DRIVERS_H
#define FC_IMU_DRIVERS_H

#include <stdbool.h>
#include "fc_types.h"

typedef enum {
    IMU_OK = 0,
    IMU_NOT_INITIALIZED,
    IMU_DEVICE_NOT_FOUND,
    IMU_BUS_ERROR
} imu_status_t;

imu_status_t l3gd20_init(void);
bool l3gd20_read(fc_imu_sample_t *sample);

imu_status_t lsm303dlhc_init(void);
bool lsm303dlhc_read(fc_imu_sample_t *sample);

#endif
