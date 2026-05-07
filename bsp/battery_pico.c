/*
    File: ws/bsp/battery_pico.c
*/

#include "battery_pico.h"

static void battery_pico_init(void *user_data) {
    battery_pico_hw_t *hw = (battery_pico_hw_t *)user_data;

    adc_init();
    adc_gpio_init(hw->adc_pin);
} 

static uint16_t battery_pico_adc_meas(void *user_data) {
    battery_pico_hw_t *hw = (battery_pico_hw_t *)user_data;
    adc_select_input(hw->adc_channel);
    return adc_read();
}

static battery_pico_hw_t bat_hw = {0};
static battery_t bat = {0};
static lpf_t bat_filter = {0};

bool battery_init(void) {
     bat_hw.adc_pin = ADC_PIN;
     bat_hw.adc_channel = ADC_BAT_CHANNEL;

    battery_hal_t bat_hal = {
        .init = battery_pico_init,
        .read = battery_pico_adc_meas, 
        .user_data = &bat_hw
    };

    battery_config_t bat_cfg = {
        .raw_to_volt_factor = BATTERY_CONVERT_FACTOR,
        .min_voltage = BATTERY_VOLT_MIN,
        .max_voltage = BATTERY_VOLT_MAX
    };

    if (!lpf_init(&bat_filter, BATTERY_LPF_ALPHA)) return false;
    return battery_manager_init(&bat, &bat_cfg, &bat_hal);
}

float battery_read(bool convert_to_percentage) {
    if (!bat.initialized) return NAN; 

    float voltage_raw = battery_manager_meas(&bat);
    if (isnan(voltage_raw)) return NAN;

    float voltage_filtered = lpf_update(&bat_filter, voltage_raw);

    if (convert_to_percentage) 
        return battery_manager_convert_to_percentage(&bat, voltage_filtered);

    return voltage_filtered;
}




