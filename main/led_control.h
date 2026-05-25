#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize the onboard WS2812 RGB LED. Must be called before any set/off. */
void led_control_init(void);

/* Set the LED to an explicit RGB value (each component 0..255). */
void led_control_set_rgb(uint8_t r, uint8_t g, uint8_t b);

/* Turn the LED off. */
void led_control_off(void);

#ifdef __cplusplus
}
#endif
