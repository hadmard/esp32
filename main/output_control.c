#include "output_control.h"

#include "driver/gpio.h"
#include "esp_log.h"

/*
 * Fill these in once the UV and white light control pins are known.
 * GPIO_NUM_NC keeps the output disabled so the firmware never drives
 * an unknown pin by accident.
 */
#define UV_LIGHT_GPIO       GPIO_NUM_NC
#define WHITE_LIGHT_GPIO    GPIO_NUM_NC
#define ACTIVE_LEVEL        1

static const char *TAG = "outputs";

static bool configure_output(gpio_num_t gpio, const char *name);
static bool set_output(gpio_num_t gpio, const char *name, bool enabled);

void output_control_init(void)
{
    (void)configure_output(UV_LIGHT_GPIO, "UV");
    (void)configure_output(WHITE_LIGHT_GPIO, "WHITE");
}

bool output_control_set_uv(bool enabled)
{
    return set_output(UV_LIGHT_GPIO, "UV", enabled);
}

bool output_control_set_white(bool enabled)
{
    return set_output(WHITE_LIGHT_GPIO, "WHITE", enabled);
}

void output_control_all_off(void)
{
    (void)output_control_set_uv(false);
    (void)output_control_set_white(false);
}

static bool configure_output(gpio_num_t gpio, const char *name)
{
    if (gpio == GPIO_NUM_NC) {
        ESP_LOGW(TAG, "%s light GPIO is not configured", name);
        return false;
    }

    gpio_config_t config = {
        .pin_bit_mask = 1ULL << gpio,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&config));
    ESP_ERROR_CHECK(gpio_set_level(gpio, !ACTIVE_LEVEL));
    ESP_LOGI(TAG, "%s light output initialized on GPIO%d", name, gpio);
    return true;
}

static bool set_output(gpio_num_t gpio, const char *name, bool enabled)
{
    if (gpio == GPIO_NUM_NC) {
        ESP_LOGW(TAG, "%s light ignored; GPIO is not configured", name);
        return false;
    }

    ESP_ERROR_CHECK(gpio_set_level(gpio, enabled ? ACTIVE_LEVEL : !ACTIVE_LEVEL));
    ESP_LOGI(TAG, "%s light %s", name, enabled ? "on" : "off");
    return true;
}
