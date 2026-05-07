/*
    File: ws/common/filters/complementary.h
*/

#ifndef COMP_FILT_H
#define COMP_FILT_H

#include <math.h>

typedef struct {
    float alpha;
    float angle;
} comp_filter_t;

static inline bool comp_filter_init(comp_filter_t *f, float alpha, float initial_angle) {
    if (!f) return false;
    if (alpha < 0.0f || alpha > 1.0f) return false;
    f->alpha = alpha;
    f->angle = initial_angle;
    return true;
}

static inline float comp_filter_update(comp_filter_t *f, float accel_angle, float gyro_rate, float dt) {
    if (!f) return NAN;
    f->angle = f->alpha * (f->angle + gyro_rate * dt) + (1 -f->alpha) * accel_angle;
    return f->angle;
}

#endif