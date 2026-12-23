#include "game.h"
extern void (*lbl_802210C0[])(void*);
extern f32 lbl_80200AF0[];
void fn_8019CAC0(void* p);
void fn_800C8B24(u8* p) {
    int dead = 0;
    if (*(u32*)(p + 0xD0) & 1) {
        fn_8019CAC0(p);
        return;
    }
    lbl_802210C0[p[0xA4]](p);
    if (*(f32*)(p + 0xB4) < lbl_80200AF0[0] || (*(f32*)(p + 0xA8) < lbl_80200AF0[0] && *(f32*)(p + 0xAC) < lbl_80200AF0[0] && *(f32*)(p + 0xB0) < lbl_80200AF0[0])) {
        dead = 1;
    }
    if (dead != 0) {
        fn_8019CAC0(p);
    }
}
