/*
    File: ws/common/math_utils.h
*/

#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <math.h>

#define PI_F                                        3.14159265358979323846f
#define RAD_TO_DEG                                  (180.0f / PI_F)

static inline float clampf(float value, float min, float max) {
    return (value > max) ? max : (value < min) ? min : value;
}

static inline int32_t clampi(int32_t value, int32_t min, int32_t max) {
    return (value > max) ? max : (value < min) ? min : value;
}

#endif