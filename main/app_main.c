#include <inttypes.h>
#include <stdbool.h>

#include "esp_chip_info.h"
#include "esp_flash.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "control";
static const gpio_num_t BLINK_GPIO = GPIO_NUM_48;
static const TickType_t BLINK_INTERVAL = pdMS_TO_TICKS(2000);

static void log_startup_info(void)
{
    esp_chip_info_t chip_info;
    uint32_t flash_size = 0;

    esp_chip_info(&chip_info);
    esp_flash_get_size(NULL, &flash_size);

    ESP_LOGI(TAG, "ESP32-S3 control firmware starting");
    ESP_LOGI(TAG, "CPU cores: %d", chip_info.cores);
    ESP_LOGI(TAG, "Silicon revision: %d", chip_info.revision);
    ESP_LOGI(TAG, "Flash size: %" PRIu32 " MB", flash_size / (1024 * 1024));
}

void app_main(void)
{
    bool led_on = false;

    log_startup_info();

    gpio_reset_pin(BLINK_GPIO);
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(BLINK_GPIO, led_on);
    ESP_LOGI(TAG, "Blinking LED on GPIO%d every 2 seconds", BLINK_GPIO);

    while (true) {
        led_on = !led_on;
        gpio_set_level(BLINK_GPIO, led_on);
        ESP_LOGI(TAG, "LED %s", led_on ? "on" : "off");
        vTaskDelay(BLINK_INTERVAL);
    }
}
