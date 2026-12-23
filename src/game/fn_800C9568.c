#include "game.h"

void PSVECAdd(s32, s32, s32);
s32 fn_800C3358(void *, s32);

void fn_800C9568(void *arg0) {
    s32 temp_r3;

    temp_r3 = arg0 + 0x74;
    PSVECAdd(temp_r3, arg0 + 0x80, temp_r3);
    if (fn_800C3358(arg0, 0x59) != 0) {
        (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x98)) + (*(f32 *)((u8 *)arg0 + 0x9C)));
    }
    (*(u8 *)((u8 *)arg0 + 0xA4)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xA4)) + 1);
}
