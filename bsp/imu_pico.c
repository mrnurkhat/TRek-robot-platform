/*
    File: ws/bsp/imu_pico.c
*/

#include "imu_pico.h"

volatile static bool mpu6050_data_ready = false;
static void imu_int_callback(uint gpio, uint32_t events) {
    mpu6050_data_ready = true;
}

static void imu_pico_init(void *user_data) {
    imu_pico_hw_t *hw = (imu_pico_hw_t *)user_data;

    i2c_init(hw->i2c_port, hw->baudrate);

    gpio_set_function(hw->imu_scl_pin, GPIO_FUNC_I2C);
    gpio_pull_up(hw->imu_scl_pin);

    gpio_set_function(hw->imu_sda_pin, GPIO_FUNC_I2C);
    gpio_pull_up(hw->imu_sda_pin);

    gpio_init(hw->imu_int_pin);
    gpio_set_dir(hw->imu_int_pin, GPIO_IN);
    
    gpio_set_irq_enabled_with_callback(
        hw->imu_int_pin,
        GPIO_IRQ_EDGE_FALL,
        true,
        &imu_int_callback
    );
}

static uint8_t imu_pico_i2c_read(void *user_data, uint8_t dev_id, uint8_t reg_id, uint8_t *data, uint8_t bytes2read) {
    imu_pico_hw_t *hw = (imu_pico_hw_t *)user_data;

    int written = i2c_write_blocking(hw->i2c_port, dev_id, &reg_id, 1, true);
    if (written < 0) return 0;

    int read = i2c_read_blocking(hw->i2c_port, dev_id, data, bytes2read, false);
    if (read < 0) return 0;

    return read;
}

static uint8_t imu_pico_i2c_write(void *user_data, uint8_t dev_id, const uint8_t *data, uint8_t bytes2write) {
    imu_pico_hw_t *hw = (imu_pico_hw_t *)user_data;

    int written = i2c_write_blocking(hw->i2c_port, dev_id, data, bytes2write, false);
    if (written < 0) return 0;

    return written;
}

static imu_pico_hw_t imu_hw = {0};
static mpu6050_t imu = {0};
static mpu6050_data_t imu_msg = {0};
static comp_filter_t imu_filter = {0};
static critical_section_t imu_critical_section;

bool imu_init(const float *gyro_bias) {
    imu_hw.i2c_port = IMU_I2C_PORT;
    imu_hw.imu_sda_pin = IMU_I2C_SDA;
    imu_hw.imu_scl_pin = IMU_I2C_SCL;
    imu_hw.imu_int_pin = IMU_I2C_INT;
    imu_hw.baudrate = IMU_I2C_BAUDRATE;

    mpu6050_hal_t imu_hal = {
        .init = imu_pico_init,
        .read = imu_pico_i2c_read,
        .write = imu_pico_i2c_write,
        .wait_ms = sleep_ms,
        .user_data = &imu_hw
    };

    mpu6050_config_t imu_cfg = {
        .smplrt_div = MPU6050_SMPLT_DIV,
        .dlpf_cfg = MPU6050_DLPF_CFG,
        .accel_range = MPU6050_ACCEL_RANGE,
        .gyro_range = MPU6050_GYRO_RANGE,
        .dev_id = MPU6050_DEV_ID,
        .int_active_low = MPU6050_ACTIVE_LOW,
        .int_open_drain = MPU6050_OPEN_DRAIN,
        .int_latch = MPU6050_LATCH
    };

    if (mpu6050_init(&imu, &imu_cfg, &imu_hal) != MPU6050_OK) return false;
    if (!gyro_bias) {
        if (mpu6050_calibrate(&imu, MPU6050_CALIB_SAMPLES) != MPU6050_OK) return false;
    } else {
        if (mpu6050_set_bias(&imu, gyro_bias) != MPU6050_OK) return false;
    }

    if (mpu6050_setup_int(&imu) != MPU6050_OK) return false;
    if (mpu6050_enable_int(&imu) != MPU6050_OK) return false;
    if (!comp_filter_init(&imu_filter, IMU_COMPLEMENTARY_ALPHA, 0.0f)) return false;
    critical_section_init(&imu_critical_section);

    return true;
}

float imu_get_pitch(float dt) {
    if (mpu6050_measure(&imu, &imu_msg) != MPU6050_OK) return NAN;

    float pitch =  get_accel_pitch(imu_msg.accel[AX], imu_msg.accel[AZ]);
    return comp_filter_update(&imu_filter, pitch, imu_msg.gyro[AY], dt);
}

bool imu_is_data_ready(void) {
    critical_section_enter_blocking(&imu_critical_section);
    bool ready = mpu6050_data_ready;
    mpu6050_data_ready = false;
    critical_section_exit(&imu_critical_section);
    return ready;
}

bool imu_is_connected(void) {
    return mpu6050_is_connected(&imu);
}