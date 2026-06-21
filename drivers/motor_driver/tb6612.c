/*
    File: ws/drivers/driver_driver/tb6612.c
*/

#include "tb6612.h"

bool tb6612_init(tb6612_t *driver, const tb6612_hal_t *hal) {
    if (!driver || !hal) return false;
    if (!hal->init || !hal->set_stby || !hal->set_pwm_a || !hal->set_ain1 || !hal->set_ain2 || 
       !hal->set_pwm_b || !hal->set_bin1 || !hal->set_bin2) return false;

    hal->init(hal->user_data);
    hal->set_stby(1, hal->user_data);
    driver->hal = *hal;
    driver->initialized = true;
    tb6612_coast(driver, false);
    tb6612_coast(driver, true);

    return true;
}

void tb6612_coast(tb6612_t *driver, tb6612_chan_t ch) {
    if (!driver || !driver->initialized) return;

    if (ch == TB6612_CHAN_B) {
        driver->hal.set_bin1(false, driver->hal.user_data);
        driver->hal.set_bin2(false, driver->hal.user_data);
    } else {
        driver->hal.set_ain1(false, driver->hal.user_data);
        driver->hal.set_ain2(false, driver->hal.user_data);
    }
}

void tb6612_forward(tb6612_t *driver, tb6612_chan_t ch, uint16_t pwm) {
    if (!driver || !driver->initialized) return;

    if (ch == TB6612_CHAN_B) {
        driver->hal.set_bin1(true, driver->hal.user_data);
        driver->hal.set_bin2(false, driver->hal.user_data);
        driver->hal.set_pwm_b(pwm, driver->hal.user_data);
    } else {
        driver->hal.set_ain1(true, driver->hal.user_data);
        driver->hal.set_ain2(false, driver->hal.user_data);
        driver->hal.set_pwm_a(pwm, driver->hal.user_data);
    }
}

void tb6612_backward(tb6612_t *driver, tb6612_chan_t ch, uint16_t pwm) {
    if (!driver || !driver->initialized) return;

    if (ch == TB6612_CHAN_B) {
        driver->hal.set_bin1(false, driver->hal.user_data);
        driver->hal.set_bin2(true, driver->hal.user_data);
        driver->hal.set_pwm_b(pwm, driver->hal.user_data);
    } else {
        driver->hal.set_ain1(false, driver->hal.user_data);
        driver->hal.set_ain2(true, driver->hal.user_data);
        driver->hal.set_pwm_a(pwm, driver->hal.user_data);
    }
}

void tb6612_brake(tb6612_t *driver, tb6612_chan_t ch) {
    if (!driver || !driver->initialized) return;

    if (ch == TB6612_CHAN_B) {
        driver->hal.set_bin1(true, driver->hal.user_data);
        driver->hal.set_bin2(true, driver->hal.user_data);
    } else {
        driver->hal.set_ain1(true, driver->hal.user_data);
        driver->hal.set_ain2(true, driver->hal.user_data);
    }
}

void tb6612_enable_standby(const tb6612_t *driver, bool enable) {
    if (!driver || !driver->initialized) return;
    driver->hal.set_stby(!enable, driver->hal.user_data);
}


