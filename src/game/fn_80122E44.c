#include "game.h"

typedef struct Fade { u16 flags; u8 pad2[0x14]; s16 current; u8 pad18[8]; s16 step; s16 target; } Fade;
void fn_80122EA4(Fade *, s32, s16);
void fn_80122FB8(Fade *);

s32 fn_80122E44(Fade *f) {
    u16 flags = f->flags;
    s16 target;
    s16 current;

    if (flags & 0x100) {
        current = f->current;
        target = f->target;
        if (current == target) {
            f->flags = flags & ~0x100;
            if (target == 0) {
                fn_80122FB8(f);
                return 1;
            }
        } else {
            fn_80122EA4(f, f->step, target);
        }
    }
    return 0;
}
