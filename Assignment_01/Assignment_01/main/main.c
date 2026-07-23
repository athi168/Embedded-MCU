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

void uart_intr_config(void)
{
    const uart_port_t uart_num = UART_NUM_0;
    // Configure a UART interrupt threshold and timeout
    uart_intr_config_t uart_intr = {
        .intr_enable_mask = UART_INTR_RXFIFO_FULL | UART_INTR_RXFIFO_TOUT,
        .rxfifo_full_thresh = 100,
        .rx_timeout_thresh = 10,
    };
    ESP_ERROR_CHECK(uart_intr_config(uart_num, &uart_intr));

// Enable UART RX FIFO full threshold and timeout interrupts
ESP_ERROR_CHECK(uart_enable_rx_intr(uart_num));
}

void read_data_uart (void)
{
    // Read data from UART.
    const uart_port_t uart_num = UART_NUM_0;
    uint8_t data[128];
    int length = 0;
    ESP_ERROR_CHECK(uart_get_buffered_data_len(uart_num, (size_t*)&length));
    length = uart_read_bytes(uart_num, data, length, 100);
}

void app_main()
{
    Led_init_register();
    Uart_init_driver();


}