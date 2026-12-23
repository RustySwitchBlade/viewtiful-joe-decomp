#include "game.h"

void fn_80121470(void *arg0, u16 *arg1) {
    u16 temp_r11;
    void *temp_r10;
    void *temp_r10_2;
    void *temp_r11_2;
    void *temp_r8;
    void *temp_r8_2;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;

    temp_r10 = (*(s32 *)((u8 *)arg0 + 0x1C));
    temp_r11 = *arg1;
    (*(s32 *)((u8 *)arg0 + 0x24)) = temp_r10;
    temp_r9 = temp_r10 + (*(s32 *)((u8 *)temp_r10 + 0x4)) + (temp_r11 & 0xFF00);
    (*(s32 *)((u8 *)arg0 + 0x28)) = temp_r9;
    temp_r8 = temp_r10 + (*(s32 *)((u8 *)temp_r10 + 0x8));
    (*(s32 *)((u8 *)arg0 + 0x2C)) = temp_r8;
    temp_r8_2 = temp_r8 + (*(u16 *)((u8 *)temp_r9 + ((temp_r11 * 2) & 0x1FE)) * 0x18);
    (*(s32 *)((u8 *)arg0 + 0x2C)) = temp_r8_2;
    temp_r11_2 = temp_r10 + (*(s32 *)((u8 *)temp_r10 + 0xC));
    (*(s32 *)((u8 *)arg0 + 0x30)) = temp_r11_2;
    (*(s32 *)((u8 *)arg0 + 0x30)) = (void *) (temp_r11_2 + ((*(s32 *)((u8 *)temp_r8_2 + 0x10)) * 0x50));
    temp_r9_2 = temp_r10 + (*(s32 *)((u8 *)temp_r10 + 0x10));
    (*(s32 *)((u8 *)arg0 + 0x34)) = temp_r9_2;
    temp_r9_3 = temp_r9_2 + ((*(s32 *)((u8 *)temp_r8_2 + 0x14)) * 0x10);
    (*(s32 *)((u8 *)arg0 + 0x34)) = temp_r9_3;
    temp_r10_2 = temp_r10 + (*(s32 *)((u8 *)temp_r10 + 0x14));
    (*(s32 *)((u8 *)arg0 + 0x38)) = temp_r10_2;
    (*(s32 *)((u8 *)arg0 + 0x38)) = (void *) (temp_r10_2 + ((*(u16 *)((u8 *)temp_r9_3 + 0xC)) * 0x2E));
}
