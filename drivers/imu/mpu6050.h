/*
    File: ws/drivers/imu/mpu6050.h
*/

#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include "math_utils.h"


// MPU6050 Register Values
#define MPU6050_MAX_DLPF_CFG                        0x07u

#define MPU6050_ACCEL_RANGE_2G                      0x00u
#define MPU6050_ACCEL_RANGE_4G                      0x08u    
#define MPU6050_ACCEL_RANGE_8G                      0x10u
#define MPU6050_ACCEL_RANGE_16G                     0x18u

#define MPU6050_GYRO_RANGE_250DPS                   0x00u
#define MPU6050_GYRO_RANGE_500DPS                   0x08u
#define MPU6050_GYRO_RANGE_1000DPS                  0x10u
#define MPU6050_GYRO_RANGE_2000DPS                  0x18u

#define MPU6050_INT_ACTIVE_LOW                      0x80u
#define MPU6050_INT_OPEN_DRAIN                      0x40u
#define MPU6050_INT_LATCH_EN                        0x20u
#define MPU6050_INT_RD_CLEAR                        0x10u

#define MPU6050_INT_DRDY_EN                         0x01u

#define MPU6050_PWR_MGMT_1_DEVICE_RESET             0x80u
#define MPU6050_PWR_MGMT_1_CLKSEL_PLL_X_GYRO        0x01u

#define MPU6050_WHO_AM_I_RESPONSE                   0x70u

// MPU6050 Register Addresses
#define MPU6050_REG_SMPLRT_DIV                      0x19u    
#define MPU6050_REG_INT_PIN_CFG                     0x37u
#define MPU6050_REG_INT_ENABLE                      0x38u
#define MPU6050_REG_ACCEL_XOUT_H                    0x3Bu
#define MPU6050_REG_PWR_MGMT_1                      0x6Bu
#define MPU6050_REG_WHO_AM_I                        0x75u

// MPU6050 Constants
#define MPU6050_MEAS_LEN                            14u
#define MPU6050_AXIS_COUNT                          3u
#define AX                                          0
#define AY                                          1
#define AZ                                          2
#define MPU6050_GRAVITY_CONST                       9.80665f
#define MPU6050_TEMP_SENSITIVITY                    340.0f
#define MPU6050_TEMP_OFFSET                         36.53f

typedef void (*i2c_init_fn)(void *user_data);
typedef uint8_t (*i2c_read_fn)(void *user_data, uint8_t dev_id, uint8_t reg_id, uint8_t *data, uint8_t bytes2read);
typedef uint8_t (*i2c_write_fn)(void *user_data, uint8_t dev_id, const uint8_t *data, uint8_t bytes2write);
typedef void (*wait_ms_fn)(uint32_t ms);

typedef struct {
    i2c_init_fn init;
    i2c_read_fn read;
    i2c_write_fn write;
    wait_ms_fn wait_ms;
    void *user_data;
} mpu6050_hal_t;

typedef struct {
    uint8_t smplrt_div;
    uint8_t dlpf_cfg;
    uint8_t accel_range;
    uint8_t gyro_range;

    uint8_t dev_id;

    // Interrupt Settings
    bool int_active_low;    // true: Active Low; false: Active High
    bool int_open_drain;    // true: Open Drain; false: Push-Pull
    bool int_latch;         // true: Latch until read; false: 50us pulse
} mpu6050_config_t;

typedef struct {
    float accel[MPU6050_AXIS_COUNT];    // in m/s^2
    float gyro[MPU6050_AXIS_COUNT];     // in deg/s
    float temp;                         // in Celsius
} mpu6050_data_t; 

typedef struct {
    mpu6050_config_t cfg;
    mpu6050_hal_t hal;

    float gyro_bias[MPU6050_AXIS_COUNT];
    int16_t accel_raw[MPU6050_AXIS_COUNT];
    int16_t gyro_raw[MPU6050_AXIS_COUNT];
    int16_t temp_raw;

    float accel_sensitivity;
    float gyro_sensitivity;

    bool initialized;
} mpu6050_t;

typedef enum {
    MPU6050_OK                      = 0,
    MPU6050_INVALID_PTR             = 1,
    MPU6050_INVALID_PARAM           = 2,
    MPU6050_INVALID_INTERFACE       = 3,

    MPU6050_COMM_ERROR              = 4,
    MPU6050_NOT_INITIALIZED         = 5,
} mpu6050_err_t;

mpu6050_err_t mpu6050_init(mpu6050_t *imu, const mpu6050_config_t *cfg, const mpu6050_hal_t *hal);

mpu6050_err_t mpu6050_setup_int(const mpu6050_t *imu);
mpu6050_err_t mpu6050_enable_int(const mpu6050_t *imu);

bool mpu6050_is_connected(const mpu6050_t *imu);
mpu6050_err_t mpu6050_measure(mpu6050_t *imu, mpu6050_data_t *msg);
mpu6050_err_t mpu6050_calibrate(mpu6050_t *imu, const uint16_t samples);

mpu6050_err_t mpu6050_get_bias(const mpu6050_t *imu, float *dest);
mpu6050_err_t mpu6050_set_bias(mpu6050_t *imu, const float *src);

#endif