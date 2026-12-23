#include "game.h"
void fn_8019CAC0(void *);
extern void (*lbl_8022106C[])(void *);
void fn_800C7098(u8 *o) {
    int dead = 0;
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        *(u32 *)(o + 0xD0) &= ~0x1000;
    } else {
        *(u32 *)(o + 0xD0) |= 0x1000;
    }
    if (*(u32 *)(o + 0xD0) & 1) {
        fn_8019CAC0(o);
        return;
    }
    lbl_8022106C[o[0xA4]](o);
    if (dead != 0) {
        fn_8019CAC0(o);
    }
}
