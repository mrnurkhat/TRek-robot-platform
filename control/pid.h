/*
    File: ws/control/pid.h
*/

#ifndef PID_H
#define PID_H

#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include "filters/lpf.h"

#define KP                                  0
#define KI                                  1
#define KD                                  2     
#define KAW                                 3
#define PID_TERM_COUNT                      4 // anti-windup gain

typedef struct {
    lpf_t rate_filter;
    float k[PID_TERM_COUNT];
    float integral;
    float prev_meas;
    float output_range;

    bool initialized;
} pid_t;

bool pid_init(pid_t *pid, const float *pid_coefs, const float output_range, const float alpha);
float pid_update(pid_t *pid, const float setpoint, const float measurement, const float dt);
void pid_change_coefs(pid_t *pid, const float *pid_coefs);
void pid_reset(pid_t *pid);

#endif