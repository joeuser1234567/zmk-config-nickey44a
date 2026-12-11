#include <assert.h>
#include "../src/lpps_acceleration.h"

int main(void) {
    for (int full = 1; full <= 127; full++) {
        int previous = 0;
        for (int value = 0; value <= 127; value++) {
            int32_t positive = 0, negative = 0;
            int sum = 0;
            for (int i = 0; i < 2 * full; i++) {
                int out = lpps_accelerate(value, full, &positive);
                assert(out == -lpps_accelerate(-value, full, &negative));
                assert(out >= value && out <= value * 2);
                if (value >= full) {
                    assert(out == value * 2);
                }
                sum += out;
            }
            int expected = value >= full ? 4 * full * value : 2 * value * (full + value);
            assert(sum == expected && positive == 0 && negative == 0);
            assert(sum >= previous);
            previous = sum;
        }
    }
    int32_t remainder = 0;
    assert(lpps_accelerate(1, 16, &remainder) == 1);
    assert(lpps_accelerate(1, 16, &remainder) == 1);
    assert(lpps_accelerate(0, 16, &remainder) == 0 && remainder == 0);
    lpps_accelerate(1, 16, &remainder);
    assert(lpps_accelerate(-1, 16, &remainder) == -1 && remainder < 0);
    return 0;
}
