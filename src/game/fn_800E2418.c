#include "game.h"

typedef struct ColorFade {
    u8 from[4];
    u8 to[4];
    u8 now[4];
    u8 padC[0x18 - 0xC];
    u16 flags;
    u8 pad1A[2];
    u32 frames;
    u32 frame;
} ColorFade;

void fn_800E2418(ColorFade *fade)
{
    if (!(fade->flags & 1)) return;
    if (fade->frame++ < fade->frames) {
        u32 t = fade->frame;
        u32 rest = fade->frames - t;
        fade->now[0] = (fade->from[0] * rest + fade->to[0] * t) / fade->frames;
        fade->now[1] = (fade->from[1] * rest + fade->to[1] * t) / fade->frames;
        fade->now[2] = (fade->from[2] * rest + fade->to[2] * t) / fade->frames;
        fade->now[3] = (fade->from[3] * rest + fade->to[3] * t) / fade->frames;
    } else if (fade->flags & 0x10) {
        fade->flags = 0;
    } else {
        fade->flags |= 2;
    }
}
