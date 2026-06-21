/*
    File: ws/bsp/config.h
*/

#ifndef CONFIG_H
#define CONFIG_H

#include "mpu6050.h"

/* ==========================================================================
    BATTERY MANAGER CONFIGURATION
========================================================================== */
#define R101                            100.0f
#define R102                            47.0f
#define REFERENCE_VOLTAGE               3.3f
#define ADC_MAX_RAW_VAL                 4095.0f
#define BATTERY_LPF_ALPHA               0.7f
#define CALIBRATION_FACTOR              0.98778f
#define BATTERY_CONVERT_FACTOR          (REFERENCE_VOLTAGE / ADC_MAX_RAW_VAL * (R101 + R102) / R102 * CALIBRATION_FACTOR) 
#define BATTERY_VOLT_MIN                6.3f
#define BATTERY_VOLT_MAX                8.4f

/* ==========================================================================
    ENCODERS CONFIGURATION
========================================================================== */
#define ENCODER_TICKS_PER_REV           937.2f
#define WHEEL_DIAMETER                  0.068f
#define ENCODER_SPEED_LPF_ALPHA         0.6f

/* ==========================================================================
    IMU CONFIGURATION
========================================================================== */
#define MPU6050_SMPLT_DIV               3
#define MPU6050_DLPF_CFG                3
#define MPU6050_ACCEL_RANGE             MPU6050_ACCEL_RANGE_4G
#define MPU6050_GYRO_RANGE              MPU6050_GYRO_RANGE_250DPS
#define MPU6050_DEV_ID                  0x68
#define MPU6050_ACTIVE_LOW              true
#define MPU6050_OPEN_DRAIN              true
#define MPU6050_LATCH                   true

#define MPU6050_CALIB_SAMPLES           1000
#define MPU6050_GYRO_OUT_RATE           ((MPU6050_DLPF_CFG == 0 || MPU6050_DLPF_CFG == 7) ? 8000.0f : 1000.0f)

#define IMU_COMPLEMENTARY_ALPHA         0.95f
#define IMU_SAMPLE_RATE                 (MPU6050_GYRO_OUT_RATE / (1.0f + MPU6050_SMPLT_DIV))
#define IMU_DT                          (1.0f / IMU_SAMPLE_RATE)

/* ==========================================================================
    BLUETOOTH CONFIGURATION
========================================================================== */
#define HC06_RX_BUFFER_SIZE             256
#define HC06_TX_BUFFER_SIZE             256

/* ==========================================================================
    MOTORS & DRIVER CONFIGURATION
========================================================================== */
#define DRIVER_PWM_WRAP                 4999    
#define MOTOR_NOMINAL_VOLTAGE           6.0f
#define MOTOR_SPEED_RANGE               100.0f
#define MOTOR_DEADZONE_PWM              10

/* ==========================================================================
    BALANCE PID CONFIGURATION
========================================================================== */
#define BALANCE_PID_LPF_ALPHA           0.5f
#define BALANCE_PID_KP                  0.0f
#define BALANCE_PID_KI                  0.0f
#define BALANCE_PID_KD                  0.0f
#define BALANCE_PID_KAW                 0.0f
#define BALANCE_PID_OUTPUT_RANGE        MOTOR_SPEED_RANGE
#define MAX_TARGET_PITCH                30.0f

#endif