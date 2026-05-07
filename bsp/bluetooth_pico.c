/*
    File: ws/bsp/bluetooth_pico.c
*/

#include "bluetooth_pico.h"

static hc06_t hc06 = {0};

static void on_hc06_uart() {
    bluetooth_pico_hw_t *hw = (bluetooth_pico_hw_t *)hc06.hal.user_data;
    
    while (uart_is_readable(hw->uart)) {
        uint8_t byte = uart_getc(hw->uart);
        hc06_rx_push_byte(&hc06, byte);
    }

    if (uart_is_writable(hw->uart)) {
        uint8_t byte;
        if (rb_pop(&hc06.tx_rb, &byte)) {
            uart_putc_raw(hw->uart, byte);
        } else {
            uart_set_irq_enables(hw->uart, true, false);
        }
    }
}

static void bluetooth_pico_init(void *user_data) {
    bluetooth_pico_hw_t *hw = (bluetooth_pico_hw_t *)user_data;

    gpio_init(hw->hc_en);
    gpio_set_dir(hw->hc_en, GPIO_OUT);
    gpio_put(hw->hc_en, true);

    gpio_init(hw->hc_st);
    gpio_set_dir(hw->hc_st, GPIO_IN);
    gpio_pull_down(hw->hc_st);

    uart_init(hw->uart, hw->baudrate);
    gpio_set_function(hw->hc_tx, GPIO_FUNC_UART);
    gpio_set_function(hw->hc_rx, GPIO_FUNC_UART);

    uart_set_fifo_enabled(hw->uart, false);

    int irq_num = (hw->uart == uart0) ? UART0_IRQ : UART1_IRQ;
    irq_set_exclusive_handler(irq_num, on_hc06_uart);
    irq_set_enabled(irq_num, true);
    uart_set_irq_enables(hw->uart, true, false);
}

static void bluetooth_pico_put_char(void *user_data, uint8_t c) {
    bluetooth_pico_hw_t *hw = (bluetooth_pico_hw_t *)user_data;
    uart_putc_raw(hw->uart, c);
}

static uint8_t bluetooth_pico_get_char(void *user_data) {
    bluetooth_pico_hw_t *hw = (bluetooth_pico_hw_t *)user_data;
    return uart_getc(hw->uart);
}

static void bluetooth_pico_irq_en(void *user_data, bool rx_en, bool tx_en) {
    bluetooth_pico_hw_t *hw = (bluetooth_pico_hw_t *)user_data;
    uart_set_irq_enables(hw->uart, rx_en, tx_en);
}

static bool bluetooth_pico_check_st_pin(void *user_data) {
    bluetooth_pico_hw_t *hw = (bluetooth_pico_hw_t *)user_data;
    return gpio_get(hw->hc_st);
}

static void bluetooth_pico_set_en(void *user_data, bool level) {
    bluetooth_pico_hw_t *hw = (bluetooth_pico_hw_t *)user_data;
    gpio_put(hw->hc_en, level);
}

static bluetooth_pico_hw_t hc06_hw = {0};
static uint8_t hc06_rx_buffer[HC06_RX_BUFFER_SIZE];
static uint8_t hc06_tx_buffer[HC06_TX_BUFFER_SIZE];

bool bluetooth_init(void) {
    hc06_hw.uart = HC06_UART_PORT;
    hc06_hw.baudrate = HC06_UART_BAUDRATE;
    hc06_hw.hc_st = HC06_ST;
    hc06_hw.hc_rx = HC06_UART_RX;
    hc06_hw.hc_tx = HC06_UART_TX;
    hc06_hw.hc_en = HC06_EN;

    hc06_hal_t hal = {
        .init = bluetooth_pico_init,
        .put_char = bluetooth_pico_put_char,
        .get_char = bluetooth_pico_get_char,
        .irq_en = bluetooth_pico_irq_en,
        .check_st_pin = bluetooth_pico_check_st_pin,
        .set_en = bluetooth_pico_set_en,
        .user_data = &hc06_hw
    };

    hc06_config_t cfg = {
        .rx_buffer = hc06_rx_buffer,
        .rx_size = sizeof(hc06_rx_buffer),
        .tx_buffer = hc06_tx_buffer,
        .tx_size = sizeof(hc06_tx_buffer)
    };

    return hc06_init(&hc06, &hal, &cfg);
}

size_t bluetooth_write(const uint8_t *data, size_t size) {
    return hc06_write(&hc06, data, size);
}

size_t bluetooth_read(uint8_t *data, size_t max_size) {
    return hc06_read(&hc06, data, max_size);
}

bool bluetooth_is_connected(void) {
    return hc06_is_connected(&hc06);
}

void bluetooth_control(bool enable) {
    hc06_disconnect(&hc06, enable);
}