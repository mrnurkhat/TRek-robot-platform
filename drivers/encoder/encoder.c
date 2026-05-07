/*
    File: ws/drivers/encoder/encoder.c
*/

#include "encoder.h"

bool encoder_init(encoder_t *enc, const encoder_config_t *cfg, const encoder_hal_t *hal) {
    if (!enc || !cfg || !hal) return false;
    if (!hal->init || !hal->get_count || !hal->user_data) return false;
    if (cfg->ticks_per_rev <= 0.0f || cfg->wheel_diameter <= 0.0f) return false; 

    hal->init(hal->user_data);
    enc->cfg = *cfg;
    enc->hal = *hal;
    enc->count = hal->get_count(hal->user_data);
    enc->ticks_per_s = 0.0f;
    enc->initialized = true;
    return true;
}

bool encoder_update(encoder_t *enc, const float dt) {
    if (!enc || !enc->initialized || dt <= 0.0f) return false;
    
    int32_t prev = enc->count;
    int32_t current = enc->hal.get_count(enc->hal.user_data);
    int32_t delta = current - prev;

    enc->count = current;
    enc->ticks_per_s = (float)delta / dt;

    return true;
}