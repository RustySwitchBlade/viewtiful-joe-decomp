#include "types.h"

/* Rounds `value` to `count` - 1 decimals; a `count` of 0 cuts it to an integer. Takes `count` decimals off the
   fraction, rounds the last but one on the last, and adds them up again. digits[0] is the place before the point. */
f32 fn_800E9F74(f32 value, int count)
{
    u8 digits[256];
    int sign;
    int whole;
    f32 fraction;
    s16 i;

    if (value < 0.0f) {
        value = -value;
        sign = -1;
    } else {
        sign = 1;
    }
    whole = value;
    fraction = value - whole;
    if (count != 0) {
        digits[0] = 0;
        for (i = 0; i < count; i++) {
            int digit;

            fraction *= 10.0f;
            digit = fraction;
            digits[i + 1] = digit;
            fraction -= digit;
        }
        if (digits[count] > 4) {
            digits[count - 1]++;
        }
        digits[count] = 0;
        fraction = 0.0f;
        for (i = count - 1; i >= 0; i--) {
            fraction /= 10.0f;
            fraction += (u32)digits[i];
        }
        fraction += whole;
        return fraction * sign;
    }
    return (f32)whole * sign;
}
