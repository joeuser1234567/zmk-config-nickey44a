#include <assert.h>
#include "../src/lpps_deadzone.h"

static void check_threshold(int threshold) {
    /* Exhaust all raw int8 XY frames, including one-axis movement and noise.
     * A real X sample must still be flushed by the Y sync, even for quiet Y. */
    bool pending = false;
    for (int x = -128; x <= 127; x++) {
        for (int y = -128; y <= 127; y++) {
            int32_t filtered_x = x, filtered_y = y;
            bool x_moves = x < -threshold || x > threshold;
            bool y_moves = y < -threshold || y > threshold;
            assert(lpps_deadzone_filter(&filtered_x, threshold, false, &pending) == x_moves);
            assert(lpps_deadzone_filter(&filtered_y, threshold, true, &pending) ==
                   (x_moves || y_moves));
            assert(filtered_x == (x_moves ? x + (x > 0 ? -threshold : threshold) : 0));
            assert(filtered_y == (y_moves ? y + (y > 0 ? -threshold : threshold) : 0));
            assert(!pending);
        }
    }
}

int main(void) {
    check_threshold(0);
    check_threshold(2);
    check_threshold(5);
    check_threshold(127);
    bool pending = false;
    int32_t value = 1;
    assert(lpps_deadzone_filter(&value, 0, true, &pending));
    assert(value == 1 && !pending);
    return 0;
}
