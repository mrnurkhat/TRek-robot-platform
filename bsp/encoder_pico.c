/*
    File: ws/bsp/encoder_pico.c
*/

#include "encoder_pico.h"

static void encoder_pico_init(void *user_data) {
    encoder_pico_hw_t *hw = (encoder_pico_hw_t *)user_data;

    pio_add_program_at_offset(hw->pio, &quadrature_encoder_program, 0);
    quadrature_encoder_program_init(hw->pio, hw->sm, hw->pin_base, 0);
}

static int32_t pico_enc_get_count(void *user_data) {
    encoder_pico_hw_t *hw = (encoder_pico_hw_t *)user_data;
    int32_t count = quadrature_encoder_get_count(hw->pio, hw->sm);
    return hw->inverted ? -count : count;
}

static encoder_pico_hw_t left_enc_hw = {0};
static encoder_t left_enc = {0};
static lpf_t left_enc_filter = {0};

static encoder_pico_hw_t right_enc_hw = {0};
static encoder_t right_enc = {0};
static lpf_t right_enc_filter = {0};

bool init_encoders(void) {
    left_enc_hw.pio = pio0;
    left_enc_hw.sm = 0;
    left_enc_hw.pin_base = LEFT_ENCODER_FIRST_PIN;
    left_enc_hw.inverted = false;

    right_enc_hw.pio = pio0;
    right_enc_hw.sm = 1;
    right_enc_hw.pin_base = RIGHT_ENCODER_FIRST_PIN;
    right_enc_hw.inverted = true;

    encoder_config_t common_enc_cfg = {
        .ticks_per_rev = ENCODER_TICKS_PER_REV,
        .wheel_diameter = WHEEL_DIAMETER
    };

    encoder_hal_t left_enc_hal = {
        .init = encoder_pico_init,
        .get_count = pico_enc_get_count,
        .user_data = &left_enc_hw
    };

    encoder_hal_t right_enc_hal = {
        .init = encoder_pico_init,
        .get_count = pico_enc_get_count,
        .user_data = &right_enc_hw
    };
    
    if (!encoder_init(&left_enc, &common_enc_cfg, &left_enc_hal)) return false;
    if (!encoder_init(&right_enc, &common_enc_cfg, &right_enc_hal)) return false;

    if (!lpf_init(&left_enc_filter, ENCODER_SPEED_LPF_ALPHA)) return false;
    if (!lpf_init(&right_enc_filter, ENCODER_SPEED_LPF_ALPHA)) return false;

    return true;
}

float get_left_encoder_mps(float dt) {
    if (!left_enc.initialized) return NAN;
    encoder_update(&left_enc, dt);
    return lpf_update(&left_enc_filter, encoder_get_mps(&left_enc));
}

float get_right_encoder_mps(float dt) {
    if (!right_enc.initialized) return NAN;
    encoder_update(&right_enc, dt);
    return lpf_update(&right_enc_filter, encoder_get_mps(&right_enc));
}
