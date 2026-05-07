/*
    File: app/shared_state.h
*/

#ifndef APP_SHARED_STATE_H
#define APP_SHARED_STATE_H

#include <stdint.h>
#include <string.h>
#include "pico/mutex.h"
#include "pid.h"

typedef struct {
    // Core 0 -> Core 1
    float pitch;
    float left_motor_effort;
    float right_motor_effort;
    float left_motor_speed;
    float right_motor_speed;
    bool is_fallen;
    
    // Core 1 -> Core 0
    float balance_pid[4]; // Kp, Ki, Kd, Kaw
    float speed_pid[4];   // Kp, Ki, Kd, Kaw
    float target_pitch;
    float target_left_motor_speed;
    float target_right_motor_speed;
    float battery_voltage;
    bool is_battery_low;

    uint8_t telemetry_mask; // Маска: bit0:pitch, bit1:speed, bit2:effort, bit3:bat
    uint32_t heart_beat; 
} robot_state_t;

void shared_state_init(void);
void shared_state_sync_core0(robot_state_t *local_state);
void shared_state_sync_core1(robot_state_t *local_state);

#endif