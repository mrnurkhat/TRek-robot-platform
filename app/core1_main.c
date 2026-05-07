/*
    File: ws/app/core1_main.c
*/

#include "core1_main.h"

static struct repeating_timer timer;
volatile static bool core1_ready = false;
static bool timer_callback(struct repeating_timer *t) {
    core1_ready = true;
    return true; 
}

void core1_main(void) {
    add_repeating_timer_ms(20, timer_callback, NULL, &timer);
    robot_state_t s_core1 = {0};
    bluetooth_init();
    battery_init();
    uint8_t battery_read_divider = 0;

    while (true) {
        process_bluetooth(&s_core1);
        if (core1_ready) {
            core1_ready = false;
            if (++battery_read_divider >= 50) {
                battery_read_divider = 0;
                s_core1.battery_voltage = battery_read(false);
                s_core1.is_battery_low = (s_core1.battery_voltage < 6.3f);
            }
            shared_state_sync_core1(&s_core1);

            char out[128] = {0};
            char temp[32];

            // Собираем строку только из тех параметров, что включены в маску
            if (s_core1.telemetry_mask & 0x01) {
                snprintf(temp, sizeof(temp), "%.2f,", s_core1.pitch);
                strcat(out, temp);
            }
            if (s_core1.telemetry_mask & 0x02) {
                snprintf(temp, sizeof(temp), "%.2f,%.2f,", s_core1.left_motor_speed, s_core1.right_motor_speed);
                strcat(out, temp);
            }
            if (s_core1.telemetry_mask & 0x04) {
                snprintf(temp, sizeof(temp), "%.1f,%.1f,", s_core1.left_motor_effort, s_core1.right_motor_effort);
                strcat(out, temp);
            }
            if (s_core1.telemetry_mask & 0x08) {
                snprintf(temp, sizeof(temp), "%.2f,", s_core1.battery_voltage);
                strcat(out, temp);
            }
        
            // Если есть данные — отправляем, предварительно добавив перевод строки
            if (strlen(out) > 0) {
                out[strlen(out) - 1] = '\n'; // Заменяем последнюю запятую на \n
                bluetooth_write((uint8_t*)out, strlen(out));
            }
        }
    }
}