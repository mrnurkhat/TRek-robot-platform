/*
    File: ws/app/comm.c
*/

#include "comm.h"

static char cmd_buffer[64];
static size_t cmd_idx = 0;

static float pending_bpid[4] = {0}; 
static bool bpid_awaiting_confirm = false; 

void process_command(const char *cmd, robot_state_t *local_state) {
    if (strcmp(cmd, "BPID OK") == 0) {
        if (bpid_awaiting_confirm) {
            // Переносим данные из буфера в рабочую структуру
            for(int i = 0; i < 4; i++) {
                local_state->balance_pid[i] = pending_bpid[i];
            }
            bpid_awaiting_confirm = false;
            
            const char *msg = "SUCCESS: BPID Applied\n";
            bluetooth_write((uint8_t*)msg, strlen(msg));
        } else {
            const char *msg = "ERROR: Nothing to confirm\n";
            bluetooth_write((uint8_t*)msg, strlen(msg));
        }
        return;
    }

    // --- 2. Разбор команды BPID: Kp, Ki, Kd, Kaw ---
    if (strncmp(cmd, "BPID:", 5) == 0) {
        char *data_ptr = cmd + 5; // Пропускаем "BPID:"
        
        // Пытаемся распарсить 4 числа через запятую
        int parsed = sscanf(data_ptr, "%f, %f, %f, %f", 
                            &pending_bpid[0], &pending_bpid[1], 
                            &pending_bpid[2], &pending_bpid[3]);

        if (parsed == 4) {
            // 1. Делаем эхо команды обратно
            char echo[128];
            snprintf(echo, sizeof(echo), "ECHO: BPID:%.2f, %.2f, %.2f, %.2f\n", 
                     pending_bpid[0], pending_bpid[1], pending_bpid[2], pending_bpid[3]);
            bluetooth_write((uint8_t*)echo, strlen(echo));

            // 2. Просим подтверждение
            const char *prompt = "Send 'BPID OK' to apply changes\n";
            bluetooth_write((uint8_t*)prompt, strlen(prompt));
            
            bpid_awaiting_confirm = true;
        } else {
            const char *error = "ERROR: Invalid BPID format. Use: BPID: Kp, Ki, Kd, Kaw\n";
            bluetooth_write((uint8_t*)error, strlen(error));
        }
        return;
    }

    if (strncmp(cmd, "TELEM:", 6) == 0) {
        const char *params = cmd + 6;
        uint8_t new_mask = 0;

        // Поиск ключевых слов в строке параметров
        if (strstr(params, "pitch"))   new_mask |= 0x01;
        if (strstr(params, "speed"))   new_mask |= 0x02;
        if (strstr(params, "effort"))  new_mask |= 0x04;
        if (strstr(params, "battery")) new_mask |= 0x08;

        local_state->telemetry_mask = new_mask;

        // Формируем ответ для подтверждения
        char resp[64];
        snprintf(resp, sizeof(resp), "TELEM OK: mask 0x%02X\n", new_mask);
        bluetooth_write((uint8_t*)resp, strlen(resp));
        return;
    }

    if (strcmp(cmd, "PING") == 0) {
        const char *response = "OK\n";
        bluetooth_write(response, strlen(response));
        return;
    } 

    bluetooth_write("Error: Unknown command\n", 24);
}

void process_bluetooth(robot_state_t *local_state) {    
    uint8_t byte;
    while (bluetooth_read(&byte, 1) > 0) {
        if (byte == '\n' || byte == '\r') {
            if (cmd_idx > 0) {
                cmd_buffer[cmd_idx] = '\0';
                process_command(cmd_buffer, local_state);
                cmd_idx = 0;
            }
        } else if (cmd_idx < sizeof(cmd_buffer) - 1) {
            cmd_buffer[cmd_idx++] = (char)byte;
        } else {
            // Buffer overflow, reset
            cmd_idx = 0;
            bluetooth_write("Error: Command too long\n", 24);
        }
           
    }
}
