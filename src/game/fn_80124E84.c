#include "game.h"

void fn_80124FA0(s32);
void fn_801250C4(s32);
void fn_80125158(s32);

void fn_80124E84(void *arg0) {
    s32 temp_r9_2;
    u32 temp_r0;
    u32 temp_r11;
    u32 temp_r7;
    u32 temp_r9;
    u8 temp_r9_3;

    if ((s32) (*(u8 *)((u8 *)arg0 + 0x26)) != 0) {
        temp_r11 = (*(s32 *)((u8 *)arg0 + 0x64));
        (*(u8 *)((u8 *)arg0 + 0x26)) = 0U;
        temp_r9 = (u32) (*(s32 *)((u8 *)arg0 + 0x88)) / temp_r11;
        (*(u16 *)((u8 *)arg0 + 0x94)) = (u16) temp_r9;
        (*(s32 *)((u8 *)arg0 + 0x84)) = (u32) ((s16) temp_r9 * temp_r11);
    } else {
        (*(u16 *)((u8 *)arg0 + 0x94)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x94)) + 1);
    }
    temp_r7 = (*(s32 *)((u8 *)arg0 + 0x64));
    temp_r0 = (*(s32 *)((u8 *)arg0 + 0x84)) + temp_r7;
    (*(s32 *)((u8 *)arg0 + 0x84)) = temp_r0;
    if (temp_r0 >= (u32) (*(s32 *)((u8 *)arg0 + 0x8C))) {
        temp_r9_2 = ((*(s16 *)((u8 *)arg0 + 0x90)) * temp_r7) + ((*(s32 *)((u8 *)arg0 + 0x8C)) % temp_r7);
        (*(s32 *)((u8 *)arg0 + 0xB4)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x74)) + temp_r9_2);
        (*(s32 *)((u8 *)arg0 + 0xB8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x78)) + temp_r9_2);
        if ((*(s32 *)((u8 *)arg0 + 0x1C)) & 4) {
            temp_r9_3 = (*(u8 *)((u8 *)arg0 + 0x98)) + 1;
            (*(u8 *)((u8 *)arg0 + 0x98)) = temp_r9_3;
            fn_80124FA0(arg0);
            return;
        }
        fn_801250C4(arg0);
        return;
    }
    if ((s16) (*(s16 *)((u8 *)arg0 + 0x90)) == (s32) ((s8) (*(u8 *)((u8 *)arg0 + 0xA0)) - 1)) {
        fn_80125158(arg0);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x97)) == 0) {
        (*(u8 *)((u8 *)arg0 + 0x98)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x98)) + 1);
    }
}
