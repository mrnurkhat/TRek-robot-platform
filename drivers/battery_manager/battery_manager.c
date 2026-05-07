/*
    File: ws/drivers/battery_manager.c
*/

#include "battery_manager.h"

bool battery_manager_init(battery_t *bat, const battery_config_t *cfg, const battery_hal_t *hal) {
    if (!bat || !cfg || !hal) return false;
    if (cfg->raw_to_volt_factor <= 0.0f || cfg->min_voltage >= cfg->max_voltage || cfg->min_voltage < 0.0f) return false;
    if (!hal->init || !hal->read || !hal->user_data) return false;
    
    hal->init(hal->user_data);
    bat->cfg = *cfg;
    bat->hal = *hal;
    bat->initialized = true;
    return true;
}

float battery_manager_meas(battery_t *bat) {
    if (!bat || !bat->initialized) return NAN;
    uint16_t raw = bat->hal.read(bat->hal.user_data);
    return (float)raw * bat->cfg.raw_to_volt_factor;
}