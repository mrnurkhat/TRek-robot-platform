/*
    File: app/shared_state.c
*/

#include "shared_state.h"

static robot_state_t state = {0};
static mutex_t state_mutex;

void shared_state_init(void) {
    mutex_init(&state_mutex);
}

void shared_state_sync_core0(robot_state_t *local_state) {
    mutex_enter_blocking(&state_mutex);
    state.pitch = local_state->pitch;
    state.left_motor_effort = local_state->left_motor_effort;
    state.right_motor_effort = local_state->right_motor_effort;
    state.left_motor_speed = local_state->left_motor_speed;
    state.right_motor_speed = local_state->right_motor_speed;
    state.is_fallen = local_state->is_fallen;

    memcpy(local_state->balance_pid, state.balance_pid, sizeof(state.balance_pid));
    memcpy(local_state->speed_pid, state.speed_pid, sizeof(state.speed_pid));

    local_state->target_pitch = state.target_pitch;
    local_state->target_left_motor_speed = state.target_left_motor_speed;
    local_state->target_right_motor_speed = state.target_right_motor_speed;
    local_state->battery_voltage = state.battery_voltage;
    local_state->is_battery_low = state.is_battery_low;

    state.heart_beat = local_state->heart_beat;
    mutex_exit(&state_mutex);
}

void shared_state_sync_core1(robot_state_t *local_state) { 
    mutex_enter_blocking(&state_mutex);
    local_state->pitch = state.pitch;
    local_state->left_motor_effort = state.left_motor_effort;
    local_state->right_motor_effort = state.right_motor_effort;
    local_state->left_motor_speed = state.left_motor_speed;
    local_state->right_motor_speed = state.right_motor_speed;
    local_state->is_fallen = state.is_fallen;

    memcpy(state.balance_pid, local_state->balance_pid, sizeof(state.balance_pid));
    memcpy(state.speed_pid, local_state->speed_pid, sizeof(state.speed_pid));

    state.target_pitch = local_state->target_pitch;
    state.target_left_motor_speed = local_state->target_left_motor_speed;
    state.target_right_motor_speed = local_state->target_right_motor_speed;
    state.battery_voltage = local_state->battery_voltage;
    state.is_battery_low = local_state->is_battery_low;

    local_state->heart_beat = state.heart_beat;
    mutex_exit(&state_mutex);
}