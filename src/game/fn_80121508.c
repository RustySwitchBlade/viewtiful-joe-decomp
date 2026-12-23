#include "game.h"

typedef struct SoundParam {
    u8 pad0[0x18];
    s32 pitch;
    u8 pad1C[8];
    s32 time;
} SoundParam;

typedef struct SoundVoice {
    u16 flags;
    u8 pad2[7];
    u8 mode;
    u8 padA[0x26];
    SoundParam *param;
    u8 pad34[0x2C];
    u32 steps;
    s32 rate;
    s16 level;
    s16 target;
    s16 delta;
    s16 count;
} SoundVoice;

f64 __ieee754_pow(f64 x, f64 y);

void fn_80121508(SoundVoice *voice)
{
    SoundParam *param;
    u32 n;

    voice->steps = 0;
    voice->rate = 1;
    voice->level = 0x7F00;
    voice->target = 0x7F00;
    voice->delta = 0;
    voice->count = 0;
    if (voice->mode == 1) {
        param = voice->param;
        voice->rate = -0x3C00000 / param->time;
        if (param->pitch != (s32)0x80000000) {
            n = __ieee754_pow(2.0, param->pitch / 78643200.0) * 1000.0;
            if (n > 4) {
                voice->steps = n / 5;
            } else {
                voice->steps = 1;
            }
            voice->delta = voice->target / voice->steps;
            voice->level = 0;
            voice->flags |= 2;
        }
    }
}
