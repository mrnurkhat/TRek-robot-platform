/*
    File: ws/drivers/bluetooth/hc06.c
*/

#include "hc06.h"

bool hc06_init(hc06_t *hc06, const hc06_hal_t *hal, const hc06_config_t *cfg) {
    if (!hc06 || !hal || !cfg) return false;
    if (!hal->init || !hal->put_char || !hal->get_char || 
        !hal->irq_en || !hal->check_st_pin ||!hal->set_en) return false;

    if (cfg->rx_size < 2 || (cfg->rx_size & (cfg->rx_size - 1)) != 0) return false;
    if (cfg->tx_size < 2 || (cfg->tx_size & (cfg->tx_size - 1)) != 0) return false;
    if (!cfg->rx_buffer || !cfg->tx_buffer) return false;

    hc06->hal = *hal;
    bool ok = rb_init(&hc06->rx_rb, cfg->rx_buffer, cfg->rx_size);
    ok = ok && rb_init(&hc06->tx_rb, cfg->tx_buffer, cfg->tx_size);
    hc06->initialized = true;
    hc06->hal.init(hc06->hal.user_data);
    return ok;
}

size_t hc06_write(hc06_t *hc06, const uint8_t *data, size_t size) {
    if (!hc06 || !hc06->initialized || !data || size == 0) return 0;

    size_t pushed = 0;
    while (pushed < size) {
        if (!rb_push(&hc06->tx_rb, data[pushed])) break;
        pushed++;
    }
    
    if (pushed > 0) {
        hc06->hal.irq_en(hc06->hal.user_data, true, true);
    }

    return pushed;
}

size_t hc06_read(hc06_t *hc06, uint8_t *data, size_t max_size) {
    if (!hc06 || !hc06->initialized || !data || max_size == 0) return 0;

    size_t read = 0;
    while (read < max_size) {
        uint8_t byte;
        if (!rb_pop(&hc06->rx_rb, &byte)) break;
        data[read++] = byte;
    }
    return read;
}

bool hc06_is_connected(const hc06_t *hc06) {
    if (!hc06 || !hc06->initialized) return false;
    return hc06->hal.check_st_pin(hc06->hal.user_data);
}

void hc06_disconnect(const hc06_t *hc06, bool disconnect) {
    if (!hc06 || !hc06->initialized) return;
    hc06->hal.set_en(hc06->hal.user_data, disconnect);
}
