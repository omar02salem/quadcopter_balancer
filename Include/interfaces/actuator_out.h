#ifndef ACTUATOR_OUT_H
#define ACTUATOR_OUT_H

#include <stdint.h>

#define ACTUATOR_MOTOR_COUNT 4U

typedef enum {
    MOTOR_FRONT = 0U,
    MOTOR_RIGHT = 1U,
    MOTOR_BACK  = 2U,
    MOTOR_LEFT  = 3U
} motor_id_t;

void actuator_out_init(void);
void actuator_out_set_motors(const float thrust[ACTUATOR_MOTOR_COUNT]);

#endif /* ACTUATOR_OUT_H */