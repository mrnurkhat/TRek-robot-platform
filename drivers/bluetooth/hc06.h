/*
    File: ws/drivers/bluetooth/hc06.h
*/

#ifndef HC06_H
#define HC06_H

#include <stdint.h>
#include <stdbool.h>
#include "ring_buffer.h"

typedef void (*uart_init_fn)(void *user_data);
typedef void (*uart_tx_byte_fn)(void *user_data, uint8_t byte);
typedef uint8_t (*uart_rx_byte_fn)(void *user_data);
typedef void (*uart_irq_en_fn)(void *user_data, bool rx_en, bool tx_en);
typedef bool (*check_st_pin_fn)(void *user_data);
typedef void (*set_en_fn)(void *user_data, bool en);

typedef struct {
    uart_init_fn init;
    uart_tx_byte_fn put_char;
    uart_rx_byte_fn get_char;
    uart_irq_en_fn irq_en;
    check_st_pin_fn check_st_pin;
    set_en_fn set_en;
    void *user_data;
} hc06_hal_t;

typedef struct {
    uint8_t *rx_buffer;
    size_t rx_size;
    uint8_t *tx_buffer;
    size_t tx_size;
} hc06_config_t;

typedef struct {
    ring_buffer_t rx_rb;
    ring_buffer_t tx_rb;
    hc06_hal_t hal;
    bool initialized;
} hc06_t;

static inline void hc06_rx_push_byte(hc06_t *hc06, uint8_t byte) {
    if (hc06 && hc06->initialized) {
        rb_push(&hc06->rx_rb, byte);
    }
}

bool hc06_init(hc06_t *hc06, const hc06_hal_t *hal, const hc06_config_t *cfg);
size_t hc06_write(hc06_t *hc06, const uint8_t *data, size_t size);
size_t hc06_read(hc06_t *hc06, uint8_t *data, size_t max_size);
bool hc06_is_connected(const hc06_t *hc06);
void hc06_disconnect(const hc06_t *hc06, bool disable);

#endif