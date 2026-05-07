/*
    File: ws/control/pid.c
*/

#include "pid.h"

bool pid_init(pid_t *pid, const float *pid_coefs, const float output_range, const float alpha) {
    if (!pid || !pid_coefs) return false;
    if (alpha < 0.0f || alpha > 1.0f) return false;
    if (output_range <= 0.0f) return false;

    pid->k[KP] = pid_coefs[KP];
    pid->k[KI] = pid_coefs[KI];
    pid->k[KD] = pid_coefs[KD];
    pid->k[KAW] = pid_coefs[KAW];

    pid->output_range = output_range;
    
    pid->integral = 0.0;
    pid->prev_meas = 0.0;

    lpf_init(&pid->rate_filter, alpha);

    pid->initialized = true;
    return true;
}

float pid_update(pid_t *pid, const float setpoint, const float measurement, const float dt) {
    if (!pid || !pid->initialized || dt <= 0.0f) return NAN;

    float error = setpoint - measurement;
    float rate = -(measurement - pid->prev_meas) / dt;
    pid->prev_meas = measurement;

    rate = lpf_update(&pid->rate_filter, rate);

    float u = pid->k[KP] * error + pid->k[KI] * pid->integral + pid->k[KD] * rate;
    float u_sat = clampf(u, -pid->output_range, pid->output_range);
    
    float aw = pid->k[KAW] * (u_sat - u);

    pid->integral += (error + aw) * dt;

    return u_sat;
}

void pid_reset(pid_t *pid) {
    if (!pid) return;

    pid->integral = 0.0;
    pid->prev_meas = 0.0;
    lpf_reset(&pid->rate_filter);
}

void pid_change_coefs(pid_t *pid, const float *pid_coefs) {
    if (!pid || !pid_coefs) return;

    pid->k[KP] = pid_coefs[KP];
    pid->k[KI] = pid_coefs[KI];
    pid->k[KD] = pid_coefs[KD];
    pid->k[KAW] = pid_coefs[KAW];
}