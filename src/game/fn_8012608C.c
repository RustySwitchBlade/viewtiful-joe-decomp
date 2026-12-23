#include "game.h"

typedef struct SoundRange {
    u8 pad0[0xA];
    s16 low;
    s16 high;
} SoundRange;

u8 fn_80126028(void);

/* Returns a random value from low to high; a range wider than 16 is covered
   in steps of a sixteenth of its width. */
s16 fn_8012608C(SoundRange *range) {
    s16 low = range->low;
    s16 high = range->high;
    s16 width;
    s16 value;

    if (low == high) {
        return low;
    }
    width = high - low;
    if (width <= 16) {
        value = fn_80126028() % (width + 1);
    } else {
        value = fn_80126028() % 17;
        value *= width / 16;
    }
    return value + low;
}
