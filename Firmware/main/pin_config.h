#pragma once
#include "driver/gpio.h"
#include "soc/gpio_num.h"
#include <stdlib.h>

//i2c
static constexpr gpio_num_t SDA = GPIO_NUM_8;
static constexpr gpio_num_t SCL = GPIO_NUM_9;

//spi
static constexpr gpio_num_t SPI_SCLK = GPIO_NUM_4;
static constexpr gpio_num_t MISO = GPIO_NUM_5;
static constexpr gpio_num_t MOSI = GPIO_NUM_6;
static constexpr gpio_num_t SPI_CS = GPIO_NUM_7;

static constexpr gpio_num_t MOSFET_CONTROL = GPIO_NUM_10;
static constexpr gpio_num_t TRIGGER = GPIO_NUM_0;
