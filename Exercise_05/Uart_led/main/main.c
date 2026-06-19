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
#define TX_PIN 17
#define RX_PIN 18

#define LED_ON 1
#define LED_OFF 2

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
  ESP_ERROR_CHECK(uart_param_config(UART_NUM_1, &uart_config));
  ESP_ERROR_CHECK(uart_set_pin(UART_NUM_1, TX_PIN, RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
  ESP_ERROR_CHECK(uart_driver_install(UART_NUM_1, 256, 0, 0, NULL, 0));
}

void process_command(int status)
{
    switch (status)
    {
        case LED_ON:
            GPIO_OUT_W1TS_REG = (1 << LED_PIN);
            uart_write_bytes(UART_NUM_1, "\r\nDen da bat!\r\n", 15);
            break;

        case LED_OFF:
            GPIO_OUT_W1TC_REG = (1 << LED_PIN);
            uart_write_bytes(UART_NUM_1, "\r\nDen da tat!\r\n", 15);
            break;

        default:
            uart_write_bytes(UART_NUM_1, "\r\nKhong xac dinh!\r\n", 15);
            break;
    }
}
int GetCommand(char *buffer)
{
    if(strcmp(buffer, "LED ON") == 0)
    {
        return LED_ON;
    }
    if(strcmp(buffer, "LED OFF") == 0)
    {
        return LED_OFF;
    }
        return 0;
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
        int len = uart_read_bytes(UART_NUM_1, data, 1, portMAX_DELAY);
        if(len > 0)
        {
            char ch = (char) data[0];
            uart_write_bytes(UART_NUM_1, &ch, 1);
            if(ch == '\r' || ch == '\n')
            {
                if(buffer_idx > 0)
                {
                buffer[buffer_idx] = '\0';
                process_command(GetCommand(buffer));
                }
                buffer_idx = 0;
                memset(buffer, 0, sizeof(buffer));
            }
            else
            {
                if(buffer_idx < sizeof(buffer) - 1)
                {
                    buffer[buffer_idx++] = ch;
                }
            }
        }
    }
}
