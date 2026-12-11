#pragma once

#include <stdint.h>

/* Per-axis gain rises from 0.5 to 2.0 over the post-deadzone input range.
 * Carry fractional counts so gentle input still moves the pointer. */
static inline int32_t lpps_accelerate(int32_t value, int32_t full_speed,
                                     int32_t *remainder) {
    if (value == 0) {
        *remainder = 0;
        return 0;
    }
    if ((value > 0 && *remainder < 0) || (value < 0 && *remainder > 0)) {
        *remainder = 0;
    }
    int32_t magnitude = value < 0 ? -value : value;
    if (magnitude >= full_speed) {
        *remainder = 0;
        return value * 2;
    }
    int32_t denominator = 2 * full_speed;
    int32_t numerator = value * (full_speed + 3 * magnitude) + *remainder;
    int32_t output = numerator / denominator;
    *remainder = numerator - output * denominator;
    return output;
}
