#include <stdio.h>
#include <pico/stdlib.h>
#include <hardware/adc.h>
#include "lcd1602_i2c/lcd1602_i2c.h"
#include "buzzer/buzzer.h"

#define SDA      16
#define SCL      17
#define AOUT_PIN 26
#define AOUT_CH  0
#define BUZZER   2
//#define DOUT     22

#define TRESHOLD 1800

int main(void) {
    stdio_init_all();
    sleep_ms(1000);

    gpio_set_function(BUZZER, GPIO_FUNC_PWM);

    LCD lcd;
    lcd_init(&lcd, 0x27, SDA, SCL, i2c0);
    lcd_clear(&lcd);

    adc_init();
    adc_gpio_init(AOUT_PIN);
    adc_select_input(AOUT_CH);

    bool new = true;
    while(true) {
        uint16_t raw = adc_read();
        float voltage = raw * 3.3f / 4095.0f;
        bool alert = (raw > TRESHOLD);

        printf("RAW: %u | V: %.2fV | ALERT: %d | TRESHOLD_ALERT: %d\n", raw, voltage, alert, raw > TRESHOLD);

        if(alert) {
            if(new == true) {
                lcd_clear(&lcd);
                lcd_string(&lcd, "GAS ALERT");
                new = !new;
            }
            play_tone(BUZZER, 262, 200);
            sleep_ms(50);
            play_tone(BUZZER, 330, 200);
            sleep_ms(25);
        }

        else {
            if(new == false) {
                lcd_clear(&lcd);
                lcd_string(&lcd, "Everthing is");
                lcd_set_cursor_pos(&lcd, 1, 0);
                lcd_string(&lcd, "normal");
                new = !new;
            }
            sleep_ms(500);
        }

        sleep_ms(25);
    }

    return 0;
}