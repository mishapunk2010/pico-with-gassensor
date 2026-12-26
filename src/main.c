#include <stdio.h>
#include <pico/stdlib.h>
#include "lcd1602_i2c/lcd1602_i2c.h"
#include "hardware/adc.h"

#define SDA      14
#define SCL      15
#define AOUT_PIN 26
#define AOUT_CH  0
//#define DOUT     22

#define TRESHOLD 1800

int main(void) {
    stdio_init_all();
    sleep_ms(1000);

    LCD lcd;
    lcd_init(&lcd, 0x27, SDA, SCL, i2c1);
    lcd_clear(&lcd);

    adc_init();
    adc_gpio_init(AOUT_PIN);
    adc_select_input(AOUT_CH);

    while(true) {
        uint16_t raw = adc_read();
        float voltage = raw * 3.3f / 4095.0f;
        bool alert = (raw > TRESHOLD);

        printf("RAW: %u | V: %.2fV | ALERT: %d | TRESHOLD_ALERT: %d\n", raw, voltage, alert, raw > TRESHOLD);
        sleep_ms(500);
    }

    return 0;
}