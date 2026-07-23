
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/ledc.h"

#include "esp_adc/adc_oneshot.h"

#include "esp_err.h"

#define LED_GPIO  GPIO_NUM_8
#define ADC_GPIO  GPIO_NUM_6
#define ADC_RESOLUTION_BITS   13
#define PWM_RESOLUTION_BITS   10
#define LEDC_MAX_DUTY ((1<<PWM_RESOLUTION_BITS) - 1)
#define ADC_MAX_VALUE ((1<<ADC_RESOLUTION_BITS) - 1)
int data_raw;
adc_oneshot_unit_handle_t adc1_handle;
void adc_init(void)
{
    adc_oneshot_unit_init_cfg_t init_config =
    {
        .unit_id = ADC_UNIT_1,
        .clk_src = ADC_RTC_CLK_SRC_DEFAULT,
        .ulp_mode = ADC_ULP_MODE_DISABLE
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc1_handle));
}

void adc_channel_init(void)
{
    adc_oneshot_chan_cfg_t config =
    {
       .atten = ADC_ATTEN_DB_12,
       .bitwidth = ADC_BITWIDTH_13
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_5, &config));
}

void adc_read(void)
{
    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC_CHANNEL_5, &data_raw));
}

void timer_config (void)
{
  ledc_timer_config_t timer_conf =
  {
    .speed_mode = LEDC_LOW_SPEED_MODE,
    .duty_resolution = LEDC_TIMER_10_BIT,
    .timer_num = LEDC_TIMER_0,
    .freq_hz = 5000,
    .clk_cfg = LEDC_AUTO_CLK
  };
  ESP_ERROR_CHECK(ledc_timer_config(&timer_conf));
}

void channel_config (void)
{
  ledc_channel_config_t channel_conf = {
    .gpio_num = LED_GPIO,
    .speed_mode = LEDC_LOW_SPEED_MODE,
    .channel = LEDC_CHANNEL_0,
    .intr_type = LEDC_INTR_DISABLE,
    .timer_sel = LEDC_TIMER_0,
    .duty = 0,
    .hpoint = 0
};
ESP_ERROR_CHECK(ledc_channel_config(&channel_conf));
}
void app_main() {
    adc_init();
    adc_channel_init();
    timer_config();
    channel_config();
    uint32_t duty;
  while (true)
  {
    adc_read();
    printf("%d\n", data_raw);
    duty = (data_raw*LEDC_MAX_DUTY)/ADC_MAX_VALUE;

    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    vTaskDelay(pdMS_TO_TICKS(500));

    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}
