#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/uart.h"

#define GPIO_BASE 0x60004000
#define MUX_BASE  0x60009000

/*OUTPUT 8*/
#define GPIO_ENABLE_W1TS_REG (*(volatile unsigned int*)(GPIO_BASE + 0x0024))
#define GPIO_OUT_W1TS_REG (*(volatile unsigned int*)(GPIO_BASE + 0x0008))
#define GPIO_OUT_W1TC_REG (*(volatile unsigned int*)(GPIO_BASE + 0x000C))

#define LED_PIN 8
#define TX_PIN 43
#define RX_PIN 44

#define LED_ON 1
#define LED_OFF 2
#define ERROR 3

void Led_init_register (void)
{
  /*IO 8 output enable register.*/
  GPIO_ENABLE_W1TS_REG = (1 << 8);
  GPIO_OUT_W1TC_REG = (1 << 8);
}

void Uart_init_driver (void)
{
  uart_config_t uart_config =
  {
      .baud_rate = 115200,
      .data_bits = UART_DATA_8_BITS,
      .parity = UART_PARITY_DISABLE,
      .stop_bits = UART_STOP_BITS_1,
      .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
      .source_clk = UART_SCLK_DEFAULT,
  };
  ESP_ERROR_CHECK(uart_param_config(UART_NUM_0, &uart_config));
  ESP_ERROR_CHECK(uart_set_pin(UART_NUM_0, TX_PIN, RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
  ESP_ERROR_CHECK(uart_driver_install(UART_NUM_0, 256, 0, 0, NULL, 0));
}

void process_command(int status)
{
    switch (status)
    {
        case LED_ON:
            GPIO_OUT_W1TS_REG = (1 << LED_PIN);
            uart_write_bytes(UART_NUM_0, "\r\nDen da bat!\r\n", 16);
            break;

        case LED_OFF:
            GPIO_OUT_W1TC_REG = (1 << LED_PIN);
            uart_write_bytes(UART_NUM_0, "\r\nDen da tat!\r\n", 16);
            break;
    }
}

void app_main()
{
    Led_init_register();
    Uart_init_driver();
    uint8_t data[128];
    char buffer[64];
    int buffer_idx= 0;
    while(1)
    {
        int len = uart_read_bytes(UART_NUM_0, data, 1, portMAX_DELAY);
        if(len > 0)
        {
            char ch = (char) data[0];
            if(buffer_idx < sizeof(buffer) - 1)
            {
                buffer[buffer_idx++] = ch;
                buffer[buffer_idx] = '\0';

                if(strcmp(buffer, "LED ON") == 0)
                {
                    process_command(LED_ON);
                    buffer_idx = 0;
                    buffer[0] = '\0';
                }
                else if(strcmp(buffer, "LED OFF") == 0)
                {
                    process_command(LED_OFF);
                    buffer_idx = 0;
                    buffer[0] = '\0';
                }
            }
        }
    }
}