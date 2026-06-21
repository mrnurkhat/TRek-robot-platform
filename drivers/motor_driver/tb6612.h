/*
    File: ws/drivers/motor_driver/tb6612.h
*/

#ifndef TB6612_H
#define TB6612_H

#include <stdbool.h>
#include <stdint.h>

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

typedef enum {
    TB6612_CHAN_A           = 0,
    TB6612_CHAN_B           = 1
} tb6612_chan_t;

typedef struct {
    tb6612_hal_t hal;
    bool initialized;
} tb6612_t;

bool tb6612_init(tb6612_t *driver, const tb6612_hal_t *hal);
void tb6612_coast(tb6612_t *driver, tb6612_chan_t ch);
void tb6612_forward(tb6612_t *driver, tb6612_chan_t ch, uint16_t pwm);
void tb6612_backward(tb6612_t *driver, tb6612_chan_t ch, uint16_t pwm);
void tb6612_brake(tb6612_t *driver, tb6612_chan_t ch);
void tb6612_enable_standby(const tb6612_t *driver, bool enable);

#endif 