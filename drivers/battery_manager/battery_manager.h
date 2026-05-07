/*
    File: ws/drivers/battery_manager.h
*/

#ifndef BATTERY_MANAGER_H 
#define BATTERY_MANAGER_H 

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

typedef void (*battery_init_fn)(void *user_data);
typedef uint16_t (*battery_read_fn)(void *user_data);

typedef struct {
    battery_init_fn init;
    battery_read_fn read;
    void *user_data;
} battery_hal_t;

typedef struct {
    float min_voltage;
    float max_voltage;
    float raw_to_volt_factor; 
} battery_config_t;

typedef struct {
    battery_config_t cfg;
    battery_hal_t hal;
    bool initialized;
} battery_t;

bool battery_manager_init(battery_t *bat, const battery_config_t *cfg, const battery_hal_t *hal);
float battery_manager_meas(battery_t *bat);

static inline float battery_manager_convert_to_percentage(const battery_t *bat, float filtered_voltage) {
     if (!bat || !bat->initialized) return NAN;
    if (filtered_voltage <= bat->cfg.min_voltage) return 0.0f;
    if (filtered_voltage >= bat->cfg.max_voltage) return 100.0f;
    return ((filtered_voltage - bat->cfg.min_voltage) / (bat->cfg.max_voltage - bat->cfg.min_voltage)) * 100.0f;
}

#endif