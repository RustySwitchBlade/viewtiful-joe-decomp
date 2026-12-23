#include "game.h"

s32 fn_80007B0C(void);
extern void *lbl_80338100;

s32 fn_80007A84(void *arg0) {
    void *held;
    s32 temp_r3;

    (*(s32 *)((u8 *)lbl_80338100 + 0x8)) = 1;
    temp_r3 = fn_80007B0C();
    if (temp_r3 != 0) {
        held = lbl_80338100;
        (*(u8 *)((u8 *)held + 0x1)) = 0;
        __asm__ volatile("" ::: "memory");
        (*(u8 *)((u8 *)held + 0x2)) = 0;
    }
    return temp_r3;
}
