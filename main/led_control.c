#include "led_control.h"

#include "esp_log.h"
#include "led_strip.h"

/* YD-ESP32-S3 onboard WS2812 RGB LED is wired to GPIO48. */
#define LED_GPIO          48
#define LED_COUNT         1
#define LED_RMT_RES_HZ    (10 * 1000 * 1000)

static const char *TAG = "led";
static led_strip_handle_t s_strip;

void led_control_init(void)
{
    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_GPIO,
        .max_leds = LED_COUNT,
        .led_model = LED_MODEL_WS2812,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
        .flags = {
            .invert_out = false,
        },
    };

    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = LED_RMT_RES_HZ,
        .mem_block_symbols = 64,
        .flags = {
            .with_dma = false,
        },
    };

    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &s_strip));
    ESP_ERROR_CHECK(led_strip_clear(s_strip));
    ESP_LOGI(TAG, "WS2812 initialized on GPIO%d", LED_GPIO);
}

void led_control_set_rgb(uint8_t r, uint8_t g, uint8_t b)
{
    ESP_ERROR_CHECK(led_strip_set_pixel(s_strip, 0, r, g, b));
    ESP_ERROR_CHECK(led_strip_refresh(s_strip));
    ESP_LOGI(TAG, "Set RGB to (%u, %u, %u)", r, g, b);
}

void led_control_off(void)
{
    ESP_ERROR_CHECK(led_strip_clear(s_strip));
    ESP_LOGI(TAG, "LED off");
}
