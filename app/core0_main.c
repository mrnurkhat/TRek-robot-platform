/*
    File: ws/app/core0_main.c
*/

#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/multicore.h"

#include "config.h"

#include "core1_main.h"
#include "shared_state.h"

#include "balance_controller.h"
#include "imu_pico.h"
#include "encoder_pico.h"
#include "driver_pico.h"

int main() {
    stdio_init_all();

    gpio_init(25);
    gpio_set_dir(25, GPIO_OUT);

    shared_state_init();
    multicore_launch_core1(core1_main);

    bool ok = imu_init(NULL);
    ok = ok && init_encoders();
    ok = ok && motors_init();
    balance_controller_init(NULL);

    robot_state_t s_core0 = {0};
    uint8_t imu_dt_divider = 0;
    
    while (true) {
        if (!ok) {
            gpio_put(25, !gpio_get(25));
            sleep_ms(100);
            continue;
        }

        if (imu_is_data_ready()) {
            s_core0.pitch = imu_get_pitch(IMU_DT);
            if (fabsf(s_core0.pitch) > MAX_TARGET_PITCH) {
                s_core0.is_fallen = true;
                s_core0.left_motor_effort = 0; 
                s_core0.right_motor_effort = 0; 
                motors_stop();
                balance_controller_reset();
            } else {
                s_core0.is_fallen = false;

                if (++imu_dt_divider >= 10) {
                    imu_dt_divider = 0;
                    s_core0.left_motor_speed = get_left_encoder_mps(IMU_DT * 10);
                    s_core0.right_motor_speed = get_right_encoder_mps(IMU_DT * 10);
                    // speed pid update
                }

                float effort = -balance_controller_update(s_core0.target_pitch, s_core0.pitch, IMU_DT);
                s_core0.left_motor_effort = effort;
                s_core0.right_motor_effort = effort; 
                motors_move(effort, 0);
            }

            // balance pid update and motor control
            s_core0.heart_beat++;
            shared_state_sync_core0(&s_core0);
            balance_controller_change_coefs(s_core0.balance_pid);
            // update motor effort limits based on battery voltage
        }
    }
}
