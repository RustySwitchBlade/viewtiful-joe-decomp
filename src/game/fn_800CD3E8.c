#include "game.h"

void fn_800C49D4(s32);

void fn_800CD3E8(void *arg0) {
    register void *temp_r29 asm("r29");
    register void *temp_r30 asm("r30");

    temp_r29 = (*(s32 *)((u8 *)arg0 + 0x258));
    fn_800C49D4(arg0);
    temp_r30 = arg0 + 0x114;
    (*(f32 *)((u8 *)arg0 + 0x5C)) = (f32) (((*(f32 *)((u8 *)temp_r30 + 0x4)) - (*(f32 *)((u8 *)temp_r30 + 0x10))) / 20.0f);
    (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) (((*(f32 *)((u8 *)temp_r30 + 0x8)) - (*(f32 *)((u8 *)temp_r30 + 0x14))) / 20.0f);
    (*(u8 *)((u8 *)arg0 + 0xA4)) = 1;
    if ((temp_r29 == NULL) || ((s32) ((*(s32 *)((u8 *)temp_r29 + 0x8C)) & 7) != 7) || ((s32) ((*(s32 *)((u8 *)temp_r29 + 0x90)) & 0xFFFF0000) != (s32) ((*(s32 *)((u8 *)temp_r30 + 0x24)) & 0xFFFF0000))) {
        (*(u8 *)((u8 *)arg0 + 0xA4)) = 4;
    }
}
