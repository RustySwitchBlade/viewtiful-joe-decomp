#include "game.h"

extern f32 lbl_801FEB68[];
extern f32 lbl_801FEB6C[];

void fn_8009FBC0(void *arg) {
    u8 *e = (u8 *)arg;
    register u32 flags asm("r11");
    register u32 clean asm("r9");
    register f32 delta asm("fr13");
    register f32 timer asm("fr0");
    delta = lbl_803381B0->value52484;
    flags = *(u32 *)(e + 0x790);

    if ((flags & 0x200) == 0) {
        if (*(u32 *)(e + 0x8c) & 0x80) {
            timer = *(f32 *)(e + 0x7a0);
            delta = timer + delta;
            *(f32 *)(e + 0x7a0) = delta;
            if ((flags & 0x400) != 0) {
                timer = lbl_801FEB68[0];
                if (delta > timer) {
                    clean = flags & ~0x00100000;
                    *(u32 *)(e + 0x790) = clean;
                    *(u32 *)(e + 0x7a8) |= 0x80000000;
                }
            }
        } else {
            *(f32 *)(e + 0x7a0) = lbl_801FEB6C[0];
        }
    }
}
