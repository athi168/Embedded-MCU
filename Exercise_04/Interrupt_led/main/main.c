#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define GPIO_BASE 0x60004000
#define MUX_BASE  0x60009000

//SETTING FUNCTIONS
#define IO_MUX_GPIO35_REG (MUX_BASE + 0x0090)
#define IO_MUX_GPIO8_REG (MUX_BASE + 0x0024)

/*INPUT 35*/
#define GPIO_IN1_REG (GPIO_BASE + 0x0040)
#define GPIO_PIN35_REG (GPIO_BASE + 0x0100)

/*OUTPUT 8*/
#define GPIO_ENABLE_W1TS_REG (GPIO_BASE + 0x0024)
#define GPIO_OUT_W1TS_REG (GPIO_BASE + 0x0008)
#define GPIO_OUT_W1TC_REG (GPIO_BASE + 0x000C)

#define Button_pin GPIO_NUM_35

void IRAM_ATTR gpio35_isr(void *arg)
{
    uint32_t button = *(volatile unsigned int*)GPIO_IN1_REG;
    if(button & (1<<3))
    {
    *(volatile unsigned int*)GPIO_OUT_W1TS_REG = (1<<8);
    }
    else{
    *(volatile unsigned int*)GPIO_OUT_W1TC_REG = (1<<8);
    }
}

void app_main() {
  /*bit 9 cua mux 35: input enable*/
  *(volatile unsigned int*)IO_MUX_GPIO35_REG |= (1<<9);
  /*bit 2 cua mũ 35: Internal pull-down enabled*/
  *(volatile unsigned int*)IO_MUX_GPIO35_REG |= (1 << 2);
  /*IO 8 output enable register.*/
  *(volatile unsigned int*)GPIO_ENABLE_W1TS_REG |= (1 << 8);
  /*Config level trigger*/
  *(volatile unsigned int*)GPIO_PIN35_REG &= ~(0x7 << 7); //reset
  *(volatile unsigned int*)GPIO_PIN35_REG |=  (0x1 << 7);
  /*Enable interrupt*/
  *(volatile unsigned int*)GPIO_PIN35_REG |= (1 << 13);

  gpio_install_isr_service(0);
  gpio_isr_handler_add(Button_pin, gpio35_isr, NULL);

  while (true) {

    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}
