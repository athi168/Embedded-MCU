/////////////////////////NHAY LED CHAN 8
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define GPIO_BASE 0x60004000
// #define MUX_BASE  0x60009000

// #define IO_MUX_GPIO8_REG (MUX_BASE + 0x0024)

#define GPIO_OUT_REG (GPIO_BASE + 0x0004)
#define GPIO_ENABLE_W1TS_REG (GPIO_BASE + 0x0024)
#define GPIO_OUT_W1TS_REG (GPIO_BASE + 0x0008)
#define GPIO_OUT_W1TC_REG (GPIO_BASE + 0x000C)

void app_main() {

  *(volatile unsigned int*)GPIO_ENABLE_W1TS_REG = (1 << 8);
  while (true) {
    *(volatile unsigned int*)GPIO_OUT_W1TS_REG = (1<<8);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    
    *(volatile unsigned int*)GPIO_OUT_W1TC_REG = (1<<8); 
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}
