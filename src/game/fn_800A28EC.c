#include "game.h"

extern s8 lbl_801FED3C[];
extern f32 lbl_801FED58[];
void *fn_8019D610(s32);

void fn_800A28EC(void *arg) {
    u8 *e = (u8 *)arg;
    u8 *object = (u8 *)fn_8019D610(*(s32 *)(e + 0x84));
    u32 flags = *(u32 *)(e + 0x8c);

    *(u32 *)(e + 0x8c) = flags & ~0x8000;
    if ((flags & 0x00400000) == 0) {
        s8 adjustment = lbl_801FED3C[*(u16 *)((u8 *)lbl_803381B0 + 0x52430)];
        *(f32 *)(object + 0x68) = *(f32 *)(object + 0x68) + (f32)adjustment;
    }
    if (*(u16 *)((u8 *)lbl_803381B0 + 0x52430) == 1) {
        f32 reset_value = lbl_801FED58[0];
        *(u32 *)(e + 0x8c) |= 0x8000;
        *(f32 *)(object + 0x68) = reset_value;
    }
}
