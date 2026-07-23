
#include <stdio.h>
#include <driver/gpio.h>

#include "esp_rom_sys.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define GPIO_BASE 0x60004000
#define MUX_BASE 0x60009000

#define DHT11_GPIO GPIO_NUM_16
#define I2C_SDA GPIO_NUM_41
#define I2C_SCL GPIO_NUM_42

/*GPIO 16*/
#define GPIO_OUT_REG (*(volatile unsigned int*) (GPIO_BASE + 0x0004))
#define GPIO_ENABLE_W1TS_REG (*(volatile unsigned int*)(GPIO_BASE + 0x0024))
#define GPIO_ENABLE_W1TC_REG (*(volatile unsigned int*)(GPIO_BASE + 0x0028))
#define GPIO_OUT_W1TS_REG (*(volatile unsigned int*)(GPIO_BASE + 0x0008))
#define GPIO_OUT_W1TC_REG (*(volatile unsigned int*)(GPIO_BASE + 0x000C))

#define GPIO_IN_REG (*(volatile unsigned int*) (GPIO_BASE + 0x003C))
#define GPIO_PIN16_REG (*(volatile unsigned int*) (GPIO_BASE + 0x00B4))
#define IO_MUX_GPIO16_REG (*(volatile unsigned int*) (MUX_BASE + 0x0044))

void dht_gpio_init()
{
    IO_MUX_GPIO16_REG |= (1<<9); //IO_MUX_FUN_IE 1: Input enabled;
    GPIO_OUT_REG |= (1<<16);
    GPIO_ENABLE_W1TS_REG = (1 << 16);

}
void dht_start_signal()
{
    GPIO_OUT_W1TC_REG = (1 << 16);
    vTaskDelay(pdMS_TO_TICKS(18));
    GPIO_OUT_W1TS_REG = (1 << 16);
    esp_rom_delay_us(30);
    GPIO_ENABLE_W1TC_REG = (1<<16);
}
/*Wait response from dht*/
esp_err_t dht_wait_response()
{
    uint16_t timeout = 100;
    while (GPIO_IN_REG & (1 << 16))        //wait input  High->Low
    {
        timeout --;
        if(timeout == 0)
        return ESP_FAIL;
    }
    while ((GPIO_IN_REG & (1 << 16)) == 0)  ////wait input  Low->High
    {
        if(timeout-- == 0)
        return ESP_FAIL;
    }
    while ((GPIO_IN_REG & (1 << 16)))       //wait input  High->Low
    {
        if(timeout-- == 0)
        return ESP_FAIL;
    }
    return ESP_OK;
}

/*read data from dht*/
uint8_t dht_read_bit()
{
    uint8_t timeout_read = 100;
    uint8_t counter = 0;
    while ((GPIO_IN_REG & (1 << 16)) == 0)
    {
        timeout_read --;
        if(timeout_read == 0)
        return 0;
    }
    timeout_read = 100;
    while ((GPIO_IN_REG & (1 << 16)))
    {
        counter++;
        if(timeout_read-- == 0)
        return 0;
    }
    // if(counter > threshold)
    //     return 1;
    // else
    //     return 0;

}


void app_main(void)
{
    dht_gpio_init();
    dht_start_signal();
    dht_wait_response();
    uint8_t bit = dht_read_bit();
    printf("%d\n", bit);
}