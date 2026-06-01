#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "freertos/FREERTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#define PIN_MOSI 32
#define PIN_MISO 35
#define PIN_CLK 25
#define PIN_CS 33

spi_device_handlet spi_device;
void spi_bus_init(void){
    spi_bus_config_t bus_config ={
    .mosi_io_num = PIN_MISO,
    .miso_io_num = PIN_MISO,
    .sclk_io_num = PIN_CLK,
    .quadwip_io_num = -1,
    .quadhd_io_num = -1,
    }
}
spi_bus_initialize(SPI2_HOST, &bus_config, SPI_DMA_CH_AUTO)

void app_main() {}