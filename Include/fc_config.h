#ifndef FC_CONFIG_H
#define FC_CONFIG_H

/* Control loop update rate in Hertz (500 Hz -> 2 ms nominal period) */
#define FC_LOOP_HZ                  500U

/* Nominal control step period in seconds */
#define FC_NOMINAL_DT_S             (1.0f / (float)FC_LOOP_HZ)

/* Complementary filter weight (higher value trusts gyro more over short intervals) */
#define FC_COMP_FILTER_ALPHA        0.98f

/* PID output saturation bounds and normalized LED brightness range [0.0, 1.0] */
#define FC_PID_OUT_MIN              (-1.0f)
#define FC_PID_OUT_MAX              (1.0f)
#define FC_LED_BRIGHTNESS_MIN       0.0f
#define FC_LED_BRIGHTNESS_MAX       1.0f

#endif /* FC_CONFIG_H */