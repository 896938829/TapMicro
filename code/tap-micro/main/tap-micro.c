#include <stdbool.h>

#include "driver/gpio.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_GPIO GPIO_NUM_3
#define BLINK_DELAY_MS 500

void app_main(void)
{
    const gpio_config_t led_config = {
        .pin_bit_mask = 1ULL << LED_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    ESP_ERROR_CHECK(gpio_config(&led_config));

    while (true) {
        ESP_ERROR_CHECK(gpio_set_level(LED_GPIO, 1));
        vTaskDelay(pdMS_TO_TICKS(BLINK_DELAY_MS));

        ESP_ERROR_CHECK(gpio_set_level(LED_GPIO, 0));
        vTaskDelay(pdMS_TO_TICKS(BLINK_DELAY_MS));
    }
}
