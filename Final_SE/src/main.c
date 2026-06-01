#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "driver/timer.h"
#include "freertos/FREERTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "esp_adc/adc_oneshot.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#define UART_PORT UART_NUM_0
#define ADC_CHANNEL_USED ADC_CHANNEL_6
#define PIN_MOSI 32
#define PIN_MISO 35
#define PIN_CLK 25
#define PIN_CS 33
#define TIMER_GROUP_USED TIMER_GROUP_0
#define TIMER_USED TIMER_0
#define TIMER_DIVIDER 80

spi_device_handlet spi_device;
void spi_bus_init(void){
    spi_bus_config_t bus_config ={
    .mosi_io_num = PIN_MOSI,
    .miso_io_num = PIN_MISO,
    .sclk_io_num = PIN_CLK,
    .quadwip_io_num = -1,
    .quadhd_io_num = -1,
    }
}
spi_bus_initialize(SPI2_HOST, &bus_config, SPI_DMA_CH_AUTO)

void mcp4132_write_register(uint8_t reg, uint8_t data){
    uint8_t tx_data[2];
    uint8_t rx_data[2];
    tx_data[0] = command;
    tx_data[1] = data;
    rx_data[0] = 0;
    rx_data[1] = 0;
    spi_transfer(tx_data, rx_data, 2);
}

void mcp4132_read_register(uint8_t reg){
    uint8_t tx_data[2];
    uint8_t rx_data[2];
    tx_data[0] = command;
    tx_data[1] = 0x00;
    rx_data[0] = 0;
    rx_data[1] = 0;
    spi_transfer(tx_data, rx_data, 2);
    return rx_data[2];
}
void bcd(int num){
    int num = 0;
    num = (num/10 | 1 <<< 4)*(num%10 | <<< 3);
    return num
}

void mcp4132_set_wiper(uint8_t reg, int N){
    N = 0;
    bcd(N);
    mcp4132_write_register(0x00, num);
    if (N < 0 || N > 127)
    {
        
    }
    
}

static adc_oneshot_uint_handle_t adc_handle;
volatile bool timer_flag = false;
static void IRAM_ATTR timer_isr_handler(void *args){
    timer_group_clr_intr_status_in_isr(TIMER_GROUP_USED, TIMER_USED);
    timer_group_enable_alarm_in_isr(TIMER_GROUP_USED, TIMER_USED);
    timer_flag = true;
}

void app_main(void) {
    adc_oneshot_uint_cfg_t adc_init_cfg ={
        .uint_id = ADC_UNIT_1,
        .upl_mode = ADC_ULP_MODE_DISABLE
    };
    adc_oneshot_new_unit(&adc_init_cfg, &adc_handle);
    adc_oneshot_chan_cfg_t adc_chan_cfg ={
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_12
    };
    adc_oneshot_config_channel(adc_handle, ADC_CHANNEL_USED, &adc_chan_cfg);

    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT
    }
    uart_param_config(UART_PORT, &uart_config);
    uart_driver_install(UART_PORT, 1024, 1024, 0, NULL, 0);

    timer_config_t timer_cfg = {
        .divider = 80,
        .counter_dir = TIMER_COUNT_UP,
        .counter_en = TIMER_PAUSE,
        .alarm_en = TIMER_ALARM_EN,
        .auto_reload = true,
        .intr_type = TIMER_INTR_LEVEL,
    };
    timer_init(TIMER_GROUP_USED, TIMER_USED, &timer_cfg);
    timer_set_counter_value(TIMER_GROUP_USED, TIMER_USED, 0);
    timer_set_alarm_value(TIMER_GROUP_USED, TIMER_USED, 100); //100us = 0.001s = 1/1000
    timer_enable_intr(TIMER_GROUP_USED, TIMER_USED)
    timer_isr_register(TIMER_GROUP_USED, TIMER_USED, timer_isr_handler, NULL, ESP_INTR_FLAG_IRAM, NULL);

    int raw = 0;
    while (1)
    {
        timer_start(TIMER_GROUP_USED, TIMER_USED);
        if (timer_flag)
        {
            timer_flag = false;
            adc_oneshot_read(adc_handle, ADC_CHANNEL_USED, &adc_raw);
            float voltage = adc_raw*3.3 / 4095;
            
            if (voltage > 1.4 )
            {
                mcp4132()
            }
            
        }
        
    }
    
}