#include "button_gpio.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"

#include "hal/gpio_types.h"
#include "imu.h"
#include "iot_button.h"
#include "pin_config.h"
#include <stdlib.h>


static void trigger_clicked(void *button_handle, void *usr_data) {
    gpio_set_level(MOSFET_CONTROL, 1);
    vTaskDelay(pdMS_TO_TICKS(20));
    gpio_set_level(MOSFET_CONTROL, 0);
}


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

    button_handle_t btn_handle = NULL;
    iot_button_new_gpio_device(&btn_cfg, &gpio_cfg, &btn_handle);
    iot_button_register_cb(btn_handle, BUTTON_SINGLE_CLICK, NULL, trigger_clicked, NULL);

    gpio_reset_pin(MOSFET_CONTROL);
    gpio_set_direction(MOSFET_CONTROL, GPIO_MODE_OUTPUT);
    gpio_set_level(MOSFET_CONTROL, 0);

}
