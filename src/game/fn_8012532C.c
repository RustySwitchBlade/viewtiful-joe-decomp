#include "game.h"

extern s32 lbl_802D95CC[];

void fn_8012532C(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r11;

    temp_r11 = (lbl_802D95CC[0] * 2) + 2;
    if ((*(u8 *)((u8 *)arg0 + 0x27)) & 2) {
        temp_r0 = (*(s32 *)((u8 *)arg0 + 0x88));
        (*(s32 *)((u8 *)arg0 + 0xAC)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x74)) + temp_r0);
        (*(s32 *)((u8 *)arg0 + 0xB0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x78)) + temp_r0);
    } else {
        (*(s32 *)((u8 *)arg0 + 0xAC)) = temp_r11;
        (*(s32 *)((u8 *)arg0 + 0xB0)) = temp_r11;
        __asm__ volatile("" ::: "memory");
    }
    temp_r0_2 = (*(s32 *)((u8 *)arg0 + 0x8C));
    (*(s32 *)((u8 *)arg0 + 0xB4)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x74)) + temp_r0_2);
    (*(s32 *)((u8 *)arg0 + 0xB8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x78)) + temp_r0_2);
}
