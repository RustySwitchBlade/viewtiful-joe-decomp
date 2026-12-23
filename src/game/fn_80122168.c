#include "game.h"

typedef struct Owner {
    u8 pad[0x146];
    u16 active146;
} Owner;

typedef struct Fade {
    u16 flags0;
    u8 pad2[8];
    u16 flagsA;
    u8 padC[4];
    Owner *owner10;
    u8 pad14[0x68 - 0x14];
    s16 current68;
    s16 target6A;
    s16 step6C;
    u16 count6E;
} Fade;

void AXSetVoiceState(Owner *, s32);

void fn_80122168(Fade *f) {
    s32 value;

    if ((f->flags0 & 6) && f->owner10->active146 != 0) {
        if (f->current68 == f->target6A) {
            if (f->flags0 & 2) {
                f->flags0 &= ~2;
            } else {
                AXSetVoiceState(f->owner10, 0);
            }
        } else {
            value = f->current68 + f->step6C;
            if (f->step6C > 0) {
                if (value > f->target6A) {
                    value = f->target6A;
                }
            } else if (value < f->target6A) {
                value = f->target6A;
            }
            f->current68 = value;
            f->count6E++;
            f->flagsA |= 1;
        }
    }
}
