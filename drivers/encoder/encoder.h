/*
    File: ws/drivers/encoder/encoder.h
*/

#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include "math_utils.h"

typedef void (*encoder_hw_init_fn)(void *user_data);
typedef int32_t (*encoder_get_count_fn)(void *user_data);

typedef struct {
    encoder_hw_init_fn init;
    encoder_get_count_fn get_count;
    void *user_data;
} encoder_hal_t;

typedef struct {
    float ticks_per_rev;
    float wheel_diameter;
} encoder_config_t;

typedef struct {
    encoder_hal_t hal;
    encoder_config_t cfg;
    int32_t count;
    float ticks_per_s;
    bool initialized;
} encoder_t;

bool encoder_init(encoder_t *enc, const encoder_config_t *cfg, const encoder_hal_t *hal);
bool encoder_update(encoder_t *enc, const float dt);

static inline float encoder_get_ticks_per_s(const encoder_t *enc) {
    if (!enc || !enc->initialized) return NAN;
    return enc->ticks_per_s;
}

static inline float encoder_get_rpm(const encoder_t *enc) {
    if (!enc || !enc->initialized) return NAN;
    return (enc->ticks_per_s / enc->cfg.ticks_per_rev) * 60.0f;
}

static inline float encoder_get_mps(const encoder_t *enc) {
    if (!enc || !enc->initialized) return NAN;
    float rev_per_s = enc->ticks_per_s / enc->cfg.ticks_per_rev;
    float m_per_s = rev_per_s * (PI_F * enc->cfg.wheel_diameter);
    return m_per_s;
}

static inline float encoder_get_angle_deg(const encoder_t *enc) {
    if (!enc || !enc->initialized) return NAN;
    float total_angle = ((float)enc->count / enc->cfg.ticks_per_rev) * 360.0f;
    return total_angle;
}

static inline float encoder_get_distance(const encoder_t *enc) {
    if (!enc || !enc->initialized) return NAN;
    float revs = (float)enc->count / enc->cfg.ticks_per_rev;
    float distance = revs * (PI_F * enc->cfg.wheel_diameter);
    return distance;
}

#endif