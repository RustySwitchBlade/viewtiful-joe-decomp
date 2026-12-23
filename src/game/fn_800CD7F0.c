#include "game.h"
extern void (*lbl_80221178[])(void*);
extern f32 lbl_80200E28[];
void fn_8019CAC0(void* p);
void fn_800CD7F0(u8* p) {
    int dead = 0;
    if (*(u32*)(p + 0xD0) & 1) {
        fn_8019CAC0(p);
        return;
    }
    lbl_80221178[p[0xA4]](p);
    if (*(f32*)(p + 0xB4) < lbl_80200E28[0] || (*(f32*)(p + 0xA8) < lbl_80200E28[0] && *(f32*)(p + 0xAC) < lbl_80200E28[0] && *(f32*)(p + 0xB0) < lbl_80200E28[0])) {
        dead = 1;
    }
    if (dead != 0) {
        fn_8019CAC0(p);
    }
}
