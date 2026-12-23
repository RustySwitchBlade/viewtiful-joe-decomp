#include "game.h"

void PSVECAdd(void *, void *, void *);

void fn_800CDB50(void *arg0) {
    register u8 temp_r9 asm("r9");
    register void *temp_r3 asm("r3");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0xA5)) + 1;
    (*(u8 *)((u8 *)arg0 + 0xA5)) = temp_r9;
    if (temp_r9 > 0x1DU) {
        temp_r3 = arg0 + 0x74;
        PSVECAdd(temp_r3, arg0 + 0x80, temp_r3);
        if (((*(f32 *)((u8 *)arg0 + 0x7C)) >= 351.5625f)) {
            (*(f32 *)((u8 *)arg0 + 0x58)) = (f32) 5.0f;
            (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) 1.0f;
            (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 351.5625f;
            (*(u8 *)((u8 *)arg0 + 0xA4)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xA4)) + 1);
            (*(u8 *)((u8 *)arg0 + 0xA5)) = 0U;
        }
    }
}
