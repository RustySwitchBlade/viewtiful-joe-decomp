#include "game.h"
extern void (*lbl_8022104C[])(void*);
void fn_8019CAC0(void* p);
void fn_800C688C(u8* p) {
    int dead = 0;
    if (*(u32*)(p + 0xD0) & 1) {
        fn_8019CAC0(p);
        return;
    }
    lbl_8022104C[p[0xA4]](p);
    if (*(f32*)(p + 0xB4) < 1.0f || (*(f32*)(p + 0xA8) < 1.0f && *(f32*)(p + 0xAC) < 1.0f && *(f32*)(p + 0xB0) < 1.0f)) {
        dead = 1;
    }
    if (dead != 0) {
        fn_8019CAC0(p);
    }
}
