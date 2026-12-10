#pragma once

#include <stdbool.h>
#include <stdint.h>

static inline bool lpps_auto_mouse_should_activate(int32_t value, int32_t threshold) {
    return value < -threshold || value > threshold;
}
