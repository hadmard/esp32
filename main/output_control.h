#pragma once

#include <stdbool.h>

void output_control_init(void);
bool output_control_set_uv(bool enabled);
bool output_control_set_white(bool enabled);
void output_control_all_off(void);
