#include "game.h"

typedef union SoundSeed {
    u16 u;
    s16 s;
} SoundSeed;

typedef struct SoundWork {
    u8 pad0[0x26];
    SoundSeed seed;
} SoundWork;

extern SoundWork lbl_802D95C0;

/* Steps the 16-bit random seed of the sound work area and returns its low byte. */
u8 fn_80126028(void) {
    SoundSeed value;
    SoundSeed seed;
    s32 low;
    s32 high;

    value = lbl_802D95C0.seed;
    seed = value;

    low = (s16)(seed.s * 3) >> 8;
    high = low & 0xFF;
    low = seed.u + low;
    high = (low & 0xFF) | (high << 8);
    value.u = high;

    if (seed.u == value.s) {
        lbl_802D95C0.seed.u = seed.u + 1;
    } else {
        lbl_802D95C0.seed = value;
    }
    return value.u;
}
