#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"

#include "lsm6ds3_reg.h"

#include "pin_config.h"
#include <stdint.h>


static constexpr char TAG[] = "IMU_TEST";


static int32_t platform_write(void *handle, uint8_t reg, const uint8_t *bufp, uint16_t len) {
    spi_transaction_t transaction = {
        .cmd = reg & 0x7F,
        .length = len * 8,
        .tx_buffer = bufp,
    };
    esp_err_t err = spi_device_polling_transmit((spi_device_handle_t)handle, &transaction);

    return (err == ESP_OK) ? 0 : -1;
}

static int32_t platform_read(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len) {
    spi_transaction_t transaction = {
        .cmd = reg | 0x80,
        .length = len * 8,
        .rxlength = len * 8,
        .rx_buffer = bufp,
    };
    esp_err_t err = spi_device_polling_transmit((spi_device_handle_t)handle, &transaction);

    return (err == ESP_OK) ? 0 : -1;
}


static spi_device_handle_t imu_handle;
static stmdev_ctx_t dev_ctx;


static void spi_init() {
    spi_bus_config_t bus_cfg = {
        .mosi_io_num = MOSI,
        .miso_io_num = MISO,
        .sclk_io_num = SPI_SCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };
    spi_bus_initialize(SPI2_HOST, &bus_cfg, SPI_DMA_CH_AUTO);

    spi_device_interface_config_t dev_cfg = {
        .command_bits = 8,
        .mode = 3,
        .clock_speed_hz = 1'000'000,
        .spics_io_num = SPI_CS,
        .queue_size = 1,
    };
    spi_bus_add_device(SPI2_HOST, &dev_cfg, &imu_handle);

    dev_ctx = (stmdev_ctx_t){
        .write_reg = platform_write,
        .read_reg = platform_read,
        .handle = imu_handle,
    };
}

void imu_main(void *args) {
    spi_init();

    vTaskDelay(pdMS_TO_TICKS(20));
    uint8_t whoamI = 0;
    lsm6ds3_device_id_get(&dev_ctx, &whoamI);

    ESP_LOGI(TAG, "WHO_AM_I = 0x%02X", whoamI);


    lsm6ds3_reset_set(&dev_ctx, PROPERTY_ENABLE);
    uint8_t rst = 1;
    do {
        lsm6ds3_reset_get(&dev_ctx, &rst);
    } while (rst);
    
    lsm6ds3_block_data_update_set(&dev_ctx, PROPERTY_ENABLE);

    lsm6ds3_xl_data_rate_set(&dev_ctx, LSM6DS3_XL_ODR_208Hz);
    lsm6ds3_xl_full_scale_set(&dev_ctx, LSM6DS3_4g);
    lsm6ds3_gy_data_rate_set(&dev_ctx, LSM6DS3_XL_ODR_208Hz);
    lsm6ds3_gy_full_scale_set(&dev_ctx, LSM6DS3_1000dps);

    int16_t raw_xl[3];
    int16_t raw_gy[3];

    for (;;) {
        lsm6ds3_acceleration_raw_get(&dev_ctx, raw_xl);
        lsm6ds3_angular_rate_raw_get(&dev_ctx, raw_gy);

        float ax = lsm6ds3_from_fs4g_to_mg(raw_xl[0]) / 1000.0f;
        float ay = lsm6ds3_from_fs4g_to_mg(raw_xl[1]) / 1000.0f;
        float az = lsm6ds3_from_fs4g_to_mg(raw_xl[2]) / 1000.0f;

        float gx = lsm6ds3_from_fs1000dps_to_mdps(raw_gy[0]) / 1000.0f;
        float gy = lsm6ds3_from_fs1000dps_to_mdps(raw_gy[1]) / 1000.0f;
        float gz = lsm6ds3_from_fs1000dps_to_mdps(raw_gy[2]) / 1000.0f;

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}