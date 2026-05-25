#include <inttypes.h>

#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_log.h"

#include "ble_server.h"
#include "led_control.h"
#include "output_control.h"

static const char *TAG = "app";

static void log_startup_info(void)
{
    esp_chip_info_t chip_info;
    uint32_t flash_size = 0;

    esp_chip_info(&chip_info);
    esp_flash_get_size(NULL, &flash_size);

    ESP_LOGI(TAG, "ESP32-S3 BLE LED control firmware starting");
    ESP_LOGI(TAG, "CPU cores: %d", chip_info.cores);
    ESP_LOGI(TAG, "Silicon revision: %d", chip_info.revision);
    ESP_LOGI(TAG, "Flash size: %" PRIu32 " MB", flash_size / (1024 * 1024));
}

void app_main(void)
{
    log_startup_info();
    output_control_init();
    led_control_init();

    /* Boot indication: dim red until the phone sends a command. */
    led_control_set_rgb(16, 0, 0);

    ble_server_start();

    ESP_LOGI(TAG, "Ready. Connect from your phone (BLE name: ESP32S3-Ctrl).");
    ESP_LOGI(TAG, "Write UTF-8 commands UV/WHITE GPIO and BOARD WS2812 ON/OFF.");
}
