/*
    File: ws/drivers/motor_driver/tb6612.h
*/

#ifndef TB6612_H
#define TB6612_H

#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include "math_utils.h"

typedef void (*hw_init_fn)(void *user_data);
typedef void (*pwm_write_fn)(uint16_t val, void *user_data);
typedef void (*gpio_write_fn)(bool level, void *user_data);

typedef struct {
    hw_init_fn init;
    gpio_write_fn set_stby;

    pwm_write_fn set_pwm_a;
    gpio_write_fn set_ain1;
    gpio_write_fn set_ain2;

    pwm_write_fn set_pwm_b;
    gpio_write_fn set_bin1;
    gpio_write_fn set_bin2;

    void *user_data;
} tb6612_hal_t;

typedef struct {
    uint16_t pwm_wrap; 
    float speed_range;
    float deadzone;
} tb6612_config_t;

typedef struct {
    tb6612_config_t cfg;
    tb6612_hal_t hal;
    bool initialized;
} tb6612_t;

bool tb6612_init(tb6612_t *motor, const tb6612_config_t *cfg, const tb6612_hal_t *hal);
void tb6612_set_speed(const tb6612_t *motor, float speed, bool apply_to_chan_a, bool apply_to_chan_b);
void tb6612_stop(const tb6612_t *motor, bool apply_to_chan_a, bool apply_to_chan_b);
void tb6612_set_stby(const tb6612_t *motor, bool stby);

#endif 