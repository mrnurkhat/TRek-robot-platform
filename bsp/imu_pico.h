/*
    File: ws/bsp/imu_pico.h
*/

#ifndef BSP_IMU_PICO_H
#define BSP_IMU_PICO_H

#include "board.h"
#include "config.h"
#include "mpu6050.h"
#include "filters/complementary.h"
#include "hardware/i2c.h"
#include "pico/stdlib.h"
#include "pico/critical_section.h"

typedef struct {
    i2c_inst_t *i2c_port;
    uint imu_sda_pin;
    uint imu_scl_pin;
    uint imu_int_pin;
    uint baudrate;
} imu_pico_hw_t;

bool imu_init(const float *gyro_bias);
float imu_get_pitch(float dt);
bool imu_is_data_ready(void);

static inline float get_accel_pitch(const float accel_x, const float accel_z) {
    return atan2f(accel_x, accel_z) * RAD_TO_DEG;
}

bool imu_is_connected(void);
#endif
