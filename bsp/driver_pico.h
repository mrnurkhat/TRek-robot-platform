/*
    File: ws/bsp/driver_pico.h
*/

#ifndef BSP_DRIVER_PICO_H
#define BSP_DRIVER_PICO_H

#include "board.h"
#include "config.h"
#include "tb6612.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h"

typedef struct {
    uint pwm_a_pin;
    uint ain1_pin;
    uint ain2_pin;
    uint pwm_b_pin;
    uint bin1_pin;
    uint bin2_pin;
    uint stby_pin;
    uint pwm_wrap;
} tb6612_pico_hw_t;

bool motors_init(void);
void motors_move(float speed, float steering);
void motors_stop(void);
void motors_set_stby(bool stby);

#endif