#include "game.h"
void *fn_8009F8A4(s32, s32);
void fn_8019284C(void *, f32 *);
void fn_80132D28(void *arg) {
    if ((*(u32 *)((u8 *)lbl_803381B0 + 0xAB0)) & 0x10000) {
        register u8 *source __asm__("r10") = fn_8009F8A4(0x8A, 3);
        if (source != 0) {
            f32 values[3];
            values[0] = *(f32 *)((u8 *)source + 0x184) + 0.0f;
            values[1] = *(f32 *)((u8 *)source + 0x188) + 50.0f;
            values[2] = *(f32 *)((u8 *)source + 0x18C) + 0.0f;
            fn_8019284C(arg, values);
        }
    } else {
        *(f32 *)((u8 *)arg + 0xA4) = 0.0f;
    }
}
