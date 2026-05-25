idf_component_register(
    SRCS
        "app_main.c"
        "led_control.c"
        "output_control.c"
        "ble_server.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES
        bt
        nvs_flash
        esp_driver_gpio
        spi_flash
        esp_system
)
