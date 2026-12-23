#include "game.h"
void *fn_8009F844(s32);
void fn_8019284C(void *, f32 *);
void fn_8019CF9C(s32);
void fn_801383F4(void *arg) {
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xAB0) & 0x4000) {
        register u8 *source __asm__("r11") = fn_8009F844(0x8F);
        if (source != 0) {
            f32 values[3];
            if (*(u32 *)((u8 *)lbl_803381B0 + 0xA90) & 0x04000000) {
                *(u32 *)((u8 *)lbl_803381B0 + 0xA8C) |= 0x8000;
                fn_8019CF9C((s32)arg);
                return;
            }
            values[0] = *(f32 *)(source + 0x184) + 0.0f;
            values[1] = *(f32 *)(source + 0x188) + 0.0f;
            values[2] = *(f32 *)(source + 0x18C) + 0.0f;
            fn_8019284C(arg, values);
        }
    }
}
