#include <assert.h>
#include "../src/lpps_deadzone.h"

int main(void) {
    /* Exhaust all raw int8 XY frames, including one-axis movement and noise.
     * A real X sample must still be flushed by the Y sync, even for quiet Y. */
    bool pending = false;
    for (int x = -128; x <= 127; x++) {
        for (int y = -128; y <= 127; y++) {
            int32_t filtered_x = x, filtered_y = y;
            bool x_moves = x < -2 || x > 2;
            bool y_moves = y < -2 || y > 2;
            assert(lpps_deadzone_filter(&filtered_x, 2, false, &pending) == x_moves);
            assert(lpps_deadzone_filter(&filtered_y, 2, true, &pending) ==
                   (x_moves || y_moves));
            assert(filtered_x == (x_moves ? x : 0));
            assert(filtered_y == (y_moves ? y : 0));
            assert(!pending);
        }
    }
    int32_t value = 1;
    assert(lpps_deadzone_filter(&value, 0, true, &pending));
    assert(value == 1 && !pending);
    return 0;
}
