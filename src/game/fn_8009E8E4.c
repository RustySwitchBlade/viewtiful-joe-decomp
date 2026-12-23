#include "game.h"


u8 fn_8009E8E4(void *arg0) {
    s32 read_12;
    register u32 temp_r11 asm("r11");
    register void *temp_r5 asm("r5");
    register void *temp_r6 asm("r6");
    register void *temp_r7 asm("r7");
    register void *temp_r8 asm("r8");

    if (!((*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x1060)) + 0x8C)) & 1) || !((*(s32 *)((u8 *)arg0 + 0x790)) & 0x08000000)) {
        temp_r8 = arg0 + 0x60;
        temp_r7 = arg0 + 0x25C;
        temp_r6 = arg0 + 0x184;
        temp_r5 = arg0 + 0x1B4;
        (*(f32 *)((u8 *)arg0 + 0x60)) = (*(f32 *)((u8 *)arg0 + 0x9EC));
        (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x9F0));
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0xC0000);
        (*(f32 *)((u8 *)arg0 + 0x68)) = (*(f32 *)((u8 *)arg0 + 0x9F4));
        temp_r11 = (*(s32 *)((u8 *)temp_r8 + 0x4));
        read_12 = (*(s32 *)((u8 *)temp_r8 + 0x8));
        (*(s32 *)((u8 *)arg0 + 0x25C)) = (*(u32 *)((u8 *)arg0 + 0x60));
        (*(s32 *)((u8 *)temp_r7 + 0x4)) = temp_r11;
        (*(s32 *)((u8 *)temp_r7 + 0x8)) = read_12;
        (*(s32 *)((u8 *)arg0 + 0x184)) = (*(s32 *)((u8 *)arg0 + 0x25C));
        (*(s32 *)((u8 *)temp_r6 + 0x4)) = temp_r11;
        (*(s32 *)((u8 *)temp_r6 + 0x8)) = read_12;
        (*(s32 *)((u8 *)arg0 + 0x1B4)) = (*(u32 *)((u8 *)arg0 + 0x184));
        (*(s32 *)((u8 *)temp_r5 + 0x4)) = temp_r11;
        (*(s32 *)((u8 *)temp_r5 + 0x8)) = read_12;
        (*(f32 *)((u8 *)arg0 + 0x70)) = 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x91)) = 0;
        (*(f32 *)((u8 *)arg0 + 0x194)) = 0.0f;
        (*(f32 *)((u8 *)arg0 + 0xB0)) = 0.0f;
        (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2D4));
        return 0;
    }
    return 1;
}
