/*
    File: ws/app/core0_main.c
*/

#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "config.h"

#include "core1_main.h"
#include "shared_state.h"

#include "encoder_pico.h"
#include "driver_pico.h"

volatile bool flag = false;
static bool callback_200hz(struct repeating_timer *t) {
    flag = true;
    return true;
}

int main() {
    stdio_init_all();

    gpio_init(25);
    gpio_set_dir(25, GPIO_OUT);

    shared_state_init();
    robot_state_t s_core0 = {0};

    multicore_launch_core1(core1_main);

    bool ok = init_encoders();
    ok = ok && motors_init();

    struct repeating_timer timer200hz;
    add_repeating_timer_us(5000, callback_200hz, NULL, &timer200hz);

    while (true) {
        if (!ok) {
            gpio_put(25, !gpio_get(25));
            sleep_ms(100);
            continue;
        }

        if (flag) {
            flag = false;

            get_left_encoder_mps();
        }
    }
}
