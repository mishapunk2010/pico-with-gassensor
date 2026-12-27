/*
    created by mishapunk2010
*/

#include <pico/stdlib.h>
#include <hardware/pwm.h>

void play_tone(uint pin, uint freq, uint duration_ms) {
    uint slice_num = pwm_gpio_to_slice_num(pin);

    if(freq == 0) {
        pwm_set_enabled(slice_num, false);
        sleep_ms(duration_ms);
        return;
    }

    pwm_set_clkdiv(slice_num, 125.0f);
    uint32_t wrap = 1000000 / freq;
    pwm_set_wrap(slice_num, wrap);

    pwm_set_gpio_level(pin, wrap / 2);
    
    pwm_set_enabled(slice_num, true);
    sleep_ms(duration_ms);

    pwm_set_enabled(slice_num, false);
}