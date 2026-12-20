#include "button_gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "imu.h"
#include "pin_config.h"

void app_main(void) {
    xTaskCreate(imu_main, "IMU main", 4096, NULL, 6, NULL);

    const button_config_t btn_cfg = {
        .long_press_time = 800,
        .short_press_time = 200,
    };

    const button_gpio_config_t gpio_cfg = {
        .gpio_num = TRIGGER,
        .active_level = 0,
    };

    button_handle_t btn = NULL;
}
