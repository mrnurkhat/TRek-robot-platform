/*
    File: ws/bsp/driver_pico.c
*/

#include "driver_pico.h"

static void tb6612_pico_init(void *user_data) {
    tb6612_pico_hw_t *hw = (tb6612_pico_hw_t *)user_data;
    
    gpio_init(hw->ain1_pin);
    gpio_init(hw->ain2_pin);
    gpio_init(hw->bin1_pin);
    gpio_init(hw->bin2_pin);
    gpio_init(hw->stby_pin);

    gpio_set_dir(hw->ain1_pin, GPIO_OUT);
    gpio_set_dir(hw->ain2_pin, GPIO_OUT);
    gpio_set_dir(hw->bin1_pin, GPIO_OUT);
    gpio_set_dir(hw->bin2_pin, GPIO_OUT);
    gpio_set_dir(hw->stby_pin, GPIO_OUT);    

    gpio_set_function(hw->pwm_a_pin, GPIO_FUNC_PWM);
    uint slice_a_num = pwm_gpio_to_slice_num(hw->pwm_a_pin);
    pwm_set_wrap(slice_a_num, hw->pwm_wrap);
    pwm_set_clkdiv(slice_a_num, 1.0f);
    pwm_set_enabled(slice_a_num, true);

    gpio_set_function(hw->pwm_b_pin, GPIO_FUNC_PWM);
    uint slice_b_num = pwm_gpio_to_slice_num(hw->pwm_b_pin);
    pwm_set_wrap(slice_b_num, hw->pwm_wrap);
    pwm_set_clkdiv(slice_b_num, 1.0f);
    pwm_set_enabled(slice_b_num, true);
}

static void pico_set_pwm_a(uint16_t val, void *user_data) {
    tb6612_pico_hw_t *hw = (tb6612_pico_hw_t *)user_data;
    // Universal PWM value (0 ... 65535) convers into duty cycle
    uint16_t duty_cycle = (uint16_t)((uint32_t)val * hw->pwm_wrap/ 65535);
    pwm_set_gpio_level(hw->pwm_a_pin, duty_cycle);
}

static void pico_set_pwm_b(uint16_t val, void *user_data) {
    tb6612_pico_hw_t *hw = (tb6612_pico_hw_t *)user_data;
    // Universal PWM value (0 ... 65535) convers into duty cycle
    uint16_t duty_cycle = (uint16_t)((uint32_t)val * hw->pwm_wrap/ 65535);
    pwm_set_gpio_level(hw->pwm_b_pin, duty_cycle);
}

static void pico_set_ain1(bool level, void *user_data) {
    tb6612_pico_hw_t *hw = (tb6612_pico_hw_t *)user_data;
    gpio_put(hw->ain1_pin, level);
}

static void pico_set_ain2(bool level, void *user_data) {
    tb6612_pico_hw_t *hw = (tb6612_pico_hw_t *)user_data;
    gpio_put(hw->ain2_pin, level);
}

static void pico_set_bin1(bool level, void *user_data) {
    tb6612_pico_hw_t *hw = (tb6612_pico_hw_t *)user_data;
    gpio_put(hw->bin1_pin, level);
}

static void pico_set_bin2(bool level, void *user_data) {
    tb6612_pico_hw_t *hw = (tb6612_pico_hw_t *)user_data;
    gpio_put(hw->bin2_pin, level);
}

static void pico_set_stby(bool level, void *user_data) {
    tb6612_pico_hw_t *hw = (tb6612_pico_hw_t *)user_data;
    gpio_put(hw->stby_pin, level);
}

static tb6612_pico_hw_t driver_hw = {0};
static tb6612_t driver = {0};
static motor_config_t cfg = {0};

bool motors_init(float battery_voltage) {
    driver_hw.pwm_a_pin = PWM_A_PIN;
    driver_hw.ain1_pin = AIN1_PIN;
    driver_hw.ain2_pin = AIN2_PIN;
    driver_hw.pwm_b_pin = PWM_B_PIN;
    driver_hw.bin1_pin = BIN2_PIN;
    driver_hw.bin2_pin = BIN1_PIN;
    driver_hw.stby_pin = DRIVER_STBY_PIN;
    driver_hw.pwm_wrap = DRIVER_PWM_WRAP;

    cfg.deadzone_pwm = MOTOR_DEADZONE_PWM;
    cfg.battery_voltage = battery_voltage;
    cfg.max_pwm = (uint16_t)(65535.0f * MOTOR_NOMINAL_VOLTAGE / battery_voltage);

    tb6612_hal_t hal = {
        .init = tb6612_pico_init,
        .set_stby = pico_set_stby,
        .set_pwm_a = pico_set_pwm_a,
        .set_ain1 = pico_set_ain1,
        .set_ain2 = pico_set_ain2,
        .set_pwm_b = pico_set_pwm_b,
        // Right motor direction is reversed
        .set_bin1 = pico_set_bin1,
        .set_bin2 = pico_set_bin2,
        .user_data = &driver_hw
    };

    return tb6612_init(&driver, &hal);
}

void motors_move(float speed, float steering) {
    // Higher level controller format in normalized percents
    float percent_l = clampf(speed + steering, -MOTOR_SPEED_RANGE, MOTOR_SPEED_RANGE);
    float percent_r = clampf(speed - steering, -MOTOR_SPEED_RANGE, MOTOR_SPEED_RANGE);

    // Converts percents to unversal PWM (0 ... 65535) and direction
    uint16_t pwm_l = (uint16_t)((float)(cfg.max_pwm - cfg.deadzone_pwm) * percent_l + (float)cfg.deadzone_pwm);
    uint16_t pwm_r = (uint16_t)((float)(cfg.max_pwm - cfg.deadzone_pwm) * percent_r + (float)cfg.deadzone_pwm);

    vel_l = (vel_l > -cfg.deadzone_pwm && vel_l < cfg.deadzone_pwm) ? 0 : vel_l;
    vel_r = (vel_r > -cfg.deadzone_pwm && vel_r < cfg.deadzone_pwm) ? 0 : vel_r;

    if (vel_l < cfg.deadzone_pwm)
        tb6612_backward(&driver, TB6612_CHAN_A, vel_l);
    else if (vel_l > cfg.deadzone_pwm)
        tb6612_forward(&driver, TB6612_CHAN_A, vel_l);
    else
        tb6612_brake(&driver, TB6612_CHAN_A);
}   

void motors_stop(void) {
    tb6612_stop(&driver, true, true);
}

void motors_set_stby(bool stby) {
    tb6612_set_stby(&driver, stby);
}