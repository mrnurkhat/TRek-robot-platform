/*
    File: ws/drivers/imu/mpu6050.c
*/

#include "mpu6050.h" 

static const float sensitivity_map[2][4] = 
    {
        {   16384.0f,  8192.0f,    4096.0f,    2048.0f  }, 
        {   131.0f,    65.5f,      32.8f,      16.4f    } 
    };

static bool mpu6050_read_raw_data(mpu6050_t *imu) {
    if (!imu) return false;
    uint8_t buffer[MPU6050_MEAS_LEN] = {0};
    uint8_t read_bytes = imu->hal.read(imu->hal.user_data, imu->cfg.dev_id, MPU6050_REG_ACCEL_XOUT_H, buffer, MPU6050_MEAS_LEN);
    if (read_bytes != MPU6050_MEAS_LEN) return false;

    imu->accel_raw[AX] = (int16_t)(buffer[0] << 8 | buffer[1]);
    imu->accel_raw[AY] = (int16_t)(buffer[2] << 8 | buffer[3]);
    imu->accel_raw[AZ] = (int16_t)(buffer[4] << 8 | buffer[5]);

    imu->temp_raw = (int16_t)(buffer[6] << 8 | buffer[7]);

    imu->gyro_raw[AX] = (int16_t)(buffer[8] << 8 | buffer[9]); 
    imu->gyro_raw[AY] = (int16_t)(buffer[10] << 8 | buffer[11]); 
    imu->gyro_raw[AZ] = (int16_t)(buffer[12] << 8 | buffer[13]); 

    return true;
}

mpu6050_err_t mpu6050_init(mpu6050_t *imu, const mpu6050_config_t *cfg, const mpu6050_hal_t *hal) {
    if (!imu || !cfg || !hal) return MPU6050_INVALID_PTR;
    if (!hal->init || !hal->read || !hal->write || !hal->wait_ms || !hal->user_data) return MPU6050_INVALID_INTERFACE;

    if (cfg->accel_range > MPU6050_ACCEL_RANGE_16G || cfg->accel_range % MPU6050_ACCEL_RANGE_4G)
        return MPU6050_INVALID_PARAM;

    if (cfg->gyro_range > MPU6050_GYRO_RANGE_2000DPS || cfg->gyro_range % MPU6050_GYRO_RANGE_500DPS)
        return MPU6050_INVALID_PARAM;

    if (cfg->dlpf_cfg > MPU6050_MAX_DLPF_CFG)
        return MPU6050_INVALID_PARAM;

    hal->init(hal->user_data);

    uint8_t buffer[5] = {0};
    uint8_t bytes_to_write = 0, written_bytes = 0;

    // Reset device
    bytes_to_write = 2;
    buffer[0] = MPU6050_REG_PWR_MGMT_1;
    buffer[1] = MPU6050_PWR_MGMT_1_DEVICE_RESET;
    written_bytes = hal->write(hal->user_data, cfg->dev_id, buffer, bytes_to_write);
    if (written_bytes != bytes_to_write) return MPU6050_COMM_ERROR;
    hal->wait_ms(100);

    // Wake up device and set clock source to PLL with X axis gyroscope reference
    buffer[1] = MPU6050_PWR_MGMT_1_CLKSEL_PLL_X_GYRO;
    written_bytes = hal->write(hal->user_data, cfg->dev_id, buffer, bytes_to_write);
    if (written_bytes != bytes_to_write) return MPU6050_COMM_ERROR;
    hal->wait_ms(100);

    // Registers configuration
    bytes_to_write = 5;
    buffer[0] = MPU6050_REG_SMPLRT_DIV;
    buffer[1] = cfg->smplrt_div;
    buffer[2] = cfg->dlpf_cfg;
    buffer[3] = cfg->gyro_range;
    buffer[4] = cfg->accel_range;
    written_bytes = hal->write(hal->user_data, cfg->dev_id, buffer, bytes_to_write);
    if (written_bytes != bytes_to_write) return MPU6050_COMM_ERROR;

    // Save validated configuration into the struct after argument validation and successful device setup
    imu->cfg = *cfg;
    imu->hal = *hal;

    imu->accel_sensitivity = sensitivity_map[0][cfg->accel_range >> 3];
    imu->gyro_sensitivity = sensitivity_map[1][cfg->gyro_range >> 3];
    imu->initialized = true;

    return MPU6050_OK;
}

mpu6050_err_t mpu6050_setup_int(const mpu6050_t *imu) {
    if (!imu) return MPU6050_INVALID_PTR;
    if (!imu->initialized) return MPU6050_NOT_INITIALIZED;

    uint8_t int_setup = 0;    
    if (imu->cfg.int_active_low) int_setup |= MPU6050_INT_ACTIVE_LOW;
    if (imu->cfg.int_open_drain) int_setup |= MPU6050_INT_OPEN_DRAIN;
    if (imu->cfg.int_latch) int_setup |= MPU6050_INT_LATCH_EN;

    // Interrupt status bit cleared by any read operation
    int_setup |= MPU6050_INT_RD_CLEAR;

    uint8_t bytes_to_write = 2;
    uint8_t buffer[2] = {MPU6050_REG_INT_PIN_CFG, int_setup};
    uint8_t written_bytes = imu->hal.write(imu->hal.user_data, imu->cfg.dev_id, buffer, bytes_to_write);
    if (written_bytes != bytes_to_write) return MPU6050_COMM_ERROR;

    return MPU6050_OK;
}

mpu6050_err_t mpu6050_enable_int(const mpu6050_t *imu) {
    if (!imu) return MPU6050_INVALID_PTR;
    if (!imu->initialized) return MPU6050_NOT_INITIALIZED;

    uint8_t bytes_to_write = 2;
    uint8_t buffer[2] = {MPU6050_REG_INT_ENABLE, MPU6050_INT_DRDY_EN};
    uint8_t written_bytes = imu->hal.write(imu->hal.user_data, imu->cfg.dev_id, buffer, bytes_to_write);
    if (written_bytes != bytes_to_write) return MPU6050_COMM_ERROR;

    return MPU6050_OK;
}

bool mpu6050_is_connected(const mpu6050_t *imu) {
    if (!imu || !imu->initialized) return false;

    uint8_t bytes_to_read = 1;
    uint8_t buffer = 0;
    uint8_t read_bytes = imu->hal.read(imu->hal.user_data, imu->cfg.dev_id, MPU6050_REG_WHO_AM_I, &buffer, bytes_to_read);

    return (read_bytes == bytes_to_read && buffer == MPU6050_WHO_AM_I_RESPONSE);
}

mpu6050_err_t mpu6050_measure(mpu6050_t *imu, mpu6050_data_t *msg) {
    if (!imu || !msg) return MPU6050_INVALID_PTR;
    if (!imu->initialized) return MPU6050_NOT_INITIALIZED;

    if (!mpu6050_read_raw_data(imu)) return MPU6050_COMM_ERROR;

    msg->temp = ((float)imu->temp_raw / MPU6050_TEMP_SENSITIVITY) + MPU6050_TEMP_OFFSET;
    for (uint8_t i = 0; i < MPU6050_AXIS_COUNT; i++) {
        msg->accel[i] = (float)(imu->accel_raw[i]) / imu->accel_sensitivity * MPU6050_GRAVITY_CONST;
        msg->gyro[i] = ((float)imu->gyro_raw[i] - imu->gyro_bias[i]) / imu->gyro_sensitivity;
    }

    return MPU6050_OK;
}

// Performs only gyro calibration, accelorometer calibration is done by finding ZMP with encoders
mpu6050_err_t mpu6050_calibrate(mpu6050_t *imu, const uint16_t samples) {
    if (!imu) return MPU6050_INVALID_PTR;
    if (!imu->initialized) return MPU6050_NOT_INITIALIZED;
    if (!samples) return MPU6050_INVALID_PARAM;

    int32_t sums[MPU6050_AXIS_COUNT] = {0};
    for (uint16_t i = 0; i < samples; i++) {
        if (!mpu6050_read_raw_data(imu)) return MPU6050_COMM_ERROR;

        for (uint8_t j = 0; j < MPU6050_AXIS_COUNT; j++)
            sums[j] += imu->gyro_raw[j];

        imu->hal.wait_ms(5);
    }

    for (uint8_t i = 0; i < MPU6050_AXIS_COUNT; i++)
        imu->gyro_bias[i] = (float)sums[i] / (float)samples;

    return MPU6050_OK;
}

mpu6050_err_t mpu6050_get_bias(const mpu6050_t *imu, float *dest) {
    if (!imu || !dest) return MPU6050_INVALID_PTR;
    if (!imu->initialized) return MPU6050_NOT_INITIALIZED;

    for (uint8_t i = 0; i < MPU6050_AXIS_COUNT; i++)
        dest[i] = imu->gyro_bias[i];

    return MPU6050_OK;
}

mpu6050_err_t mpu6050_set_bias(mpu6050_t *imu, const float *src) {
    if (!imu || !src) return MPU6050_INVALID_PTR;
    if (!imu->initialized) return MPU6050_NOT_INITIALIZED;

    for (uint8_t i = 0; i < MPU6050_AXIS_COUNT; i++)
        imu->gyro_bias[i] = src[i];

    return MPU6050_OK;
}