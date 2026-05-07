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
    pwm_set_gpio_level(hw->pwm_a_pin, val);
}

static void pico_set_pwm_b(uint16_t val, void *user_data) {
    tb6612_pico_hw_t *hw = (tb6612_pico_hw_t *)user_data;
    pwm_set_gpio_level(hw->pwm_b_pin, val);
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

static tb6612_pico_hw_t motor_hw = {0};
static tb6612_t motors = {0};

bool motors_init(void) {
    motor_hw.pwm_a_pin = PWM_A_PIN;
    motor_hw.ain1_pin = AIN1_PIN;
    motor_hw.ain2_pin = AIN2_PIN;
    motor_hw.pwm_b_pin = PWM_B_PIN;
    motor_hw.bin1_pin = BIN2_PIN;
    motor_hw.bin2_pin = BIN1_PIN;
    motor_hw.stby_pin = DRIVER_STBY_PIN;
    motor_hw.pwm_wrap = DRIVER_PWM_WRAP;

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
        .user_data = &motor_hw
    };

    tb6612_config_t cfg = {
        .pwm_wrap = motor_hw.pwm_wrap,
        .speed_range = MOTOR_SPEED_RANGE,
        .deadzone = MOTOR_DEADZONE
    };

    return tb6612_init(&motors, &cfg, &hal);
}

void motors_move(float speed, float steering) {
    float vel_l = speed + steering;
    float vel_r = speed - steering;

    tb6612_set_speed(&motors, vel_l, true, false);
    tb6612_set_speed(&motors, vel_r, false, true);
}

void motors_stop(void) {
    tb6612_stop(&motors, true, true);
}

void motors_set_stby(bool stby) {
    tb6612_set_stby(&motors, stby);
}