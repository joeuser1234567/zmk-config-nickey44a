#pragma once

#include <stdbool.h>
#include <stdint.h>

/* LPPS sends X followed by Y with sync on Y. Keep that sync when X moved,
 * even if Y is filtered, but drop an entirely idle frame. */
static inline bool lpps_deadzone_filter(int32_t *value, int32_t threshold, bool sync,
                                       bool *frame_has_motion) {
    if (*value >= -threshold && *value <= threshold) {
        *value = 0;
    } else {
        /* Start at one count beyond the boundary instead of jumping directly
         * to threshold + 1; preserve the gain for stronger input. */
        *value += *value > 0 ? -threshold : threshold;
    }
    *frame_has_motion |= *value != 0;
    bool forward = *value != 0 || (sync && *frame_has_motion);
    if (sync) {
        *frame_has_motion = false;
    }
    return forward;
}
