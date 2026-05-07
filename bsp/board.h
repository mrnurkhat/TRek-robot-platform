/*
    File: ws/bsp/board.h
*/

#ifndef BOARD_H
#define BOARD_H

/* ==========================================================================
    BATTERY MANAGER PINOUT
========================================================================== */
#define ADC_PIN                         28
#define ADC_BAT_CHANNEL                 2   

/* ==========================================================================
    ENCODERS PINOUT
========================================================================== */
#define LEFT_ENCODER_FIRST_PIN          0
#define RIGHT_ENCODER_FIRST_PIN         14

/* ==========================================================================
    IMU PINOUT
========================================================================== */
#define IMU_I2C_PORT                    i2c1
#define IMU_I2C_SDA                     2
#define IMU_I2C_SCL                     3
#define IMU_I2C_INT                     4
#define IMU_I2C_BAUDRATE                400000

/* ==========================================================================
    BLUETOOTH PINOUT
========================================================================== */
#define HC06_UART_PORT                  uart0
#define HC06_EN                         8
#define HC06_UART_RX                    16
#define HC06_UART_TX                    17
#define HC06_ST                         9          
#define HC06_UART_BAUDRATE              9600

/* ==========================================================================
    MOTORS DRIVER PINOUT
========================================================================== */
#define DRIVER_STBY_PIN                 21     
// Left Motor (A)
#define PWM_A_PIN                       27
#define AIN2_PIN                        26
#define AIN1_PIN                        22
// Right Motor (B)
#define PWM_B_PIN                       18
#define BIN2_PIN                        19
#define BIN1_PIN                        20

#endif