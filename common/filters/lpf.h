/*
    File: ws/common/filters/lpf.h
*/

#ifndef LPF_H
#define LPF_H

#include "math_utils.h"
#include <math.h>

typedef struct {
    float alpha;
    float prev_output;
} lpf_t;

static inline bool lpf_init(lpf_t *f, const float alpha) {
    if (!f || alpha < 0.0f || alpha > 1.0f) return false;
    f->alpha = alpha;
    f->prev_output = 0.0f;
    return true;
}

static inline float lpf_update(lpf_t *f, const float input) {
    if (!f) return NAN;
    f->prev_output = f->alpha * f->prev_output + (1.0f - f->alpha) * input;
    return f->prev_output;
}

static inline void lpf_reset(lpf_t *f) {
    if (!f) return;
    f->prev_output = 0.0;
}

#endif