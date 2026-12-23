#include "game.h"

void *fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);

void fn_80164230(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    s32 temp_r11;
    s32 temp_r9;
    void *temp_r10;
    void *temp_r3;
    void *temp_r7;
    void *temp_r8;

    temp_r3 = fn_8009F3C4(-1, 0x10140047, 0x86, 1, 0xB, 0x202, 0xFF, 0, 0.0f, farg0, farg1, farg2);
    if (temp_r3 != NULL) {
        temp_r10 = temp_r3 + 0x6C;
        temp_r11 = (*(s32 *)((u8 *)arg0 + 0x8));
        temp_r8 = temp_r3 + 0x1A8;
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0x4));
        temp_r7 = temp_r3 + 0x190;
        (*(s32 *)((u8 *)temp_r3 + 0x6C)) = (s32) (*(s32 *)((u8 *)arg0 + 0x0));
        (*(s32 *)((u8 *)temp_r10 + 0x4)) = temp_r9;
        (*(s32 *)((u8 *)temp_r10 + 0x8)) = temp_r11;
        (*(s32 *)((u8 *)temp_r3 + 0x1A8)) = (s32) (*(s32 *)((u8 *)temp_r3 + 0x6C));
        (*(s32 *)((u8 *)temp_r8 + 0x4)) = temp_r9;
        (*(s32 *)((u8 *)temp_r8 + 0x8)) = temp_r11;
        (*(s32 *)((u8 *)temp_r3 + 0x190)) = (s32) (*(s32 *)((u8 *)temp_r3 + 0x1A8));
        (*(s32 *)((u8 *)temp_r7 + 0x4)) = temp_r9;
        (*(s32 *)((u8 *)temp_r7 + 0x8)) = temp_r11;
    }
}
