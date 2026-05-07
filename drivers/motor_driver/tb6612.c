/*
    File: ws/drivers/motor_driver/tb6612.c
*/

#include "tb6612.h"

bool tb6612_init(tb6612_t *motor, const tb6612_config_t *cfg, const tb6612_hal_t *hal) {
    if (!motor || !cfg || !hal) return false;
    if (!hal->init || !hal->set_stby || !hal->set_pwm_a || !hal->set_ain1 || !hal->set_ain2 || 
       !hal->set_pwm_b || !hal->set_bin1 || !hal->set_bin2 || !hal->user_data) return false;

    if (cfg->speed_range <= 0.0f || cfg->deadzone < 0.0f || cfg->deadzone >= cfg->speed_range) return false;
    hal->init(hal->user_data);
    hal->set_stby(1, hal->user_data);
    motor->hal = *hal;
    motor->cfg = *cfg;
    motor->initialized = true;
    tb6612_stop(motor, true, true);

    return true;
}

void tb6612_set_speed(const tb6612_t *motor, float speed, bool apply_to_chan_a, bool apply_to_chan_b) {
    if (!motor || !motor->initialized) return;
    if (!apply_to_chan_a && !apply_to_chan_b) return;

    speed = clampf(speed, -motor->cfg.speed_range, motor->cfg.speed_range);
    float abs_speed = fabsf(speed);

    if (speed > motor->cfg.deadzone) {
        if (apply_to_chan_a) {
            motor->hal.set_ain1(1, motor->hal.user_data);
            motor->hal.set_ain2(0, motor->hal.user_data);
        } 
        if (apply_to_chan_b) {
            motor->hal.set_bin1(1, motor->hal.user_data);
            motor->hal.set_bin2(0, motor->hal.user_data);
        }
    } else if (speed < -motor->cfg.deadzone) {
        if (apply_to_chan_a) {
            motor->hal.set_ain1(0, motor->hal.user_data);
            motor->hal.set_ain2(1, motor->hal.user_data);
        }
        if (apply_to_chan_b) {
            motor->hal.set_bin1(0, motor->hal.user_data);
            motor->hal.set_bin2(1, motor->hal.user_data);
        }
    } else {
        abs_speed = 0.0f;

        if (apply_to_chan_a) {
            motor->hal.set_ain1(1, motor->hal.user_data);
            motor->hal.set_ain2(1, motor->hal.user_data);
        }
        if (apply_to_chan_b) {
            motor->hal.set_bin1(1, motor->hal.user_data);
            motor->hal.set_bin2(1, motor->hal.user_data);
        }
    }

    uint16_t pwm_value = (uint16_t)(abs_speed * motor->cfg.pwm_wrap / motor->cfg.speed_range);

    if (apply_to_chan_a) motor->hal.set_pwm_a(pwm_value, motor->hal.user_data);
    if (apply_to_chan_b) motor->hal.set_pwm_b(pwm_value, motor->hal.user_data);
}

void tb6612_stop(const tb6612_t *motor, bool apply_to_chan_a, bool apply_to_chan_b) {
    if (!motor || !motor->initialized) return;
    if (!apply_to_chan_a && !apply_to_chan_b) return;

    if (apply_to_chan_a) {
        motor->hal.set_ain1(0, motor->hal.user_data);
        motor->hal.set_ain2(0, motor->hal.user_data);
        motor->hal.set_pwm_a(0, motor->hal.user_data);
    }

    if (apply_to_chan_b) {
        motor->hal.set_bin1(0, motor->hal.user_data);
        motor->hal.set_bin2(0, motor->hal.user_data);
        motor->hal.set_pwm_b(0, motor->hal.user_data);
    }
}

void tb6612_set_stby(const tb6612_t *motor, bool stby) {
    motor->hal.set_stby(!stby, motor->hal.user_data);
}


