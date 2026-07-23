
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
#define GPIO_ENABLE_REG (*(volatile unsigned int*)(GPIO_BASE + 0x0020))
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

    GPIO_OUT_W1TC_REG = (1 << 16);              // Kéo xuống Low
    vTaskDelay(pdMS_TO_TICKS(18));

    GPIO_OUT_W1TS_REG = (1 << 16);              // Đưa lên High
    esp_rom_delay_us(30);                       // Giữ High 20~40 us

    GPIO_ENABLE_W1TC_REG = (1 << 16);           // Release -> chuyển sang input

    printf("IN after release = %d\n", (GPIO_IN_REG >> 16) & 1);

    esp_rom_delay_us(100);

    printf("IN after 100us = %d\n", (GPIO_IN_REG >> 16) & 1);

    printf("GPIO_ENABLE = 0x%08X\n", GPIO_ENABLE_REG);
}
/*Wait response from dht*/
esp_err_t dht_wait_response()
{
    uint32_t timeout = 10000;
    // while (GPIO_IN_REG & (1 << 16))        //wait input  High->Low
    // {
    //     timeout --;
    //     if(timeout == 0)
    //     return ESP_FAIL;
    // }
    // while ((GPIO_IN_REG & (1 << 16)) == 0)  ////wait input  Low->High
    // {
    //     if(timeout-- == 0)
    //     return ESP_FAIL;
    // }
    // while ((GPIO_IN_REG & (1 << 16)))       //wait input  High->Low
    // {
    //     if(timeout-- == 0)
    //     return ESP_FAIL;
    // }
    // return ESP_OK;
    while (GPIO_IN_REG & (1 << 16))
{
    if (timeout-- == 0)
    {
        printf("Fail 1\n");
        return ESP_FAIL;
    }
}

timeout = 10000;

while ((GPIO_IN_REG & (1 << 16)) == 0)
{
    if (timeout-- == 0)
    {
        printf("Fail 2\n");
        return ESP_FAIL;
    }
}

timeout = 100;

while (GPIO_IN_REG & (1 << 16))
{
    if (timeout-- == 0)
    {
        printf("Fail 3\n");
        return ESP_FAIL;
    }
}

printf("Response OK\n");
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
return 0;

}


void app_main(void)
{

printf("Start\n");

dht_gpio_init();
printf("Init OK\n");

dht_start_signal();
printf("Start signal OK\n");

if (dht_wait_response() == ESP_OK)
{
    printf("Response OK\n");
}
else
{
    printf("Response FAIL\n");
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

uint8_t bit = dht_read_bit();
printf("Bit = %d\n", bit);
}