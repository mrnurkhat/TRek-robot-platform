/*
    File: ws/bsp/bluetooth_pico.h
*/

#ifndef BSP_BLUETOOTH_PICO_H
#define BSP_BLUETOOTH_PICO_H

#include "board.h"
#include "config.h"
#include "hc06.h"
#include "pico/stdlib.h"
#include "hardware/uart.h"

typedef struct {
    uart_inst_t *uart;
    uint baudrate;
    uint hc_st;
    uint hc_rx;
    uint hc_tx;
    uint hc_en;
} bluetooth_pico_hw_t;

bool bluetooth_init(void);
size_t bluetooth_write(const uint8_t *data, size_t size);
size_t bluetooth_read(uint8_t *data, size_t max_size);
bool bluetooth_is_connected(void);
void bluetooth_disconnect(bool disable);

#endif