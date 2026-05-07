/*
    File: ws/app/comm.h
*/

#ifndef APP_COMM_H
#define APP_COMM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bluetooth_pico.h"
#include "shared_state.h"

void process_bluetooth(robot_state_t *local_state);
void process_command(const char *cmd, robot_state_t *local_state);

#endif