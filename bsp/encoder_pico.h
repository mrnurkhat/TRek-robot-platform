/*
    File: ws/bsp/encoder_pico.h
*/

#ifndef BSP_ENCODER_PICO_H
#define BSP_ENCODER_PICO_H

#include "board.h"
#include "config.h"
#include "encoder.h"
#include "hardware/pio.h"
#include "quadrature_encoder.pio.h"
#include "filters/lpf.h"

typedef struct {
    PIO pio;
    uint sm;
    uint pin_base;
    bool inverted;
} encoder_pico_hw_t;

bool init_encoders(void);
float get_left_encoder_mps(float dt);
float get_right_encoder_mps(float dt);


#endif 