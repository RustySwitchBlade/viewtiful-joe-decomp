#include "game.h"

typedef struct Effect {
    u8 pad0[0xA4];
    u8 stateA4;
    u8 padA5[0xD0 - 0xA5];
    u32 flagsD0;
} Effect;

void fn_8019CAC0(void *);

extern void (*lbl_80221078[])(Effect *);

/* Passes the effect to fn_8019CAC0 when flag 1 is set; else calls the handler of its state and copies flag 0x08000000 of
   flagsA70 to flag 0x1000. done is never set here. */
void fn_800C74B0(Effect *effect)
{
    s32 done = 0;

    if (effect->flagsD0 & 1) {
        fn_8019CAC0(effect);
        return;
    }
    lbl_80221078[effect->stateA4](effect);
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        effect->flagsD0 &= ~0x1000;
    } else {
        effect->flagsD0 |= 0x1000;
    }
    if (done) {
        fn_8019CAC0(effect);
    }
}
