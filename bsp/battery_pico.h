/*
    File: ws/bsp/battery_pico.h
*/

#ifndef BSP_BATTERY_PICO_H
#define BSP_BATTERY_PICO_H

#include "board.h"
#include "config.h"
#include "battery_manager.h"
#include "filters/lpf.h"
#include "hardware/adc.h"
#include <math.h>

typedef struct {
    uint adc_pin;
    uint adc_channel;
} battery_pico_hw_t;

bool battery_init(void);
float battery_read(bool convert_to_percentage);

#endif