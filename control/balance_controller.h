/*
    File: control/balance_controller.h
*/

#ifndef BALANCE_CONTROLLER_H
#define BALANCE_CONTROLLER_H

#include "pid.h"
#include "config.h"

bool balance_controller_init(const float *pid_coefs);
float balance_controller_update(const float setpoint, const float measurement, const float dt);
void balance_controller_change_coefs(const float *pid_coefs);
void balance_controller_reset(void);

#endif