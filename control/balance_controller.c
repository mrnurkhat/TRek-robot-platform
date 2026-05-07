/*
    File: control/balance_controller.c
*/

#include "balance_controller.h"

static pid_t balance_pid = {0};

bool balance_controller_init(const float *pid_coefs) {
    float default_coefs[PID_TERM_COUNT] = {BALANCE_PID_KP, BALANCE_PID_KI, BALANCE_PID_KD, BALANCE_PID_KAW};
    if (!pid_coefs) pid_coefs = default_coefs;
    return pid_init(&balance_pid, pid_coefs, BALANCE_PID_OUTPUT_RANGE * 0.75f, BALANCE_PID_LPF_ALPHA);
}

float balance_controller_update(const float setpoint, const float measurement, const float dt) {
    return pid_update(&balance_pid, setpoint, measurement, dt);
}

void balance_controller_change_coefs(const float *pid_coefs) {
    if (!pid_coefs) return;
    pid_change_coefs(&balance_pid, pid_coefs);
}

void balance_controller_reset(void) {
    pid_reset(&balance_pid);
}