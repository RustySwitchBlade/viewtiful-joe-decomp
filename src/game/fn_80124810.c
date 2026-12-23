#include "game.h"

typedef struct Ramp { u16 flags; u8 pad2[0x44]; u16 current; u8 pad48[4]; s16 step; s16 target; } Ramp;

void fn_80124810(Ramp *r, s32 frames, s32 target) {
    s16 diff;

    if (r->flags & 0x200) {
        r->flags &= ~0x200;
    }
    r->target = target << 8;
    diff = (target << 8) - r->current;
    r->step = diff / frames;
    if (r->step == 0) {
        r->step = diff > 0 ? 1 : -1;
    }
    r->flags |= 0x100;
}
