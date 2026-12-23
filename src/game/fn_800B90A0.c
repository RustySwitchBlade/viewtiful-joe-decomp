#include "game.h"

void fn_800A270C(s32, s32);
void fn_800FE8C0(s32, s32, s32);

void fn_800B90A0(void *arg0) {
    register u8 temp_r10 asm("r10");
    register u8 temp_r9 asm("r9");
    register u8 temp_r11 asm("r11");

    if ((s16) (*(s16 *)((u8 *)arg0 + 0x6EA)) != 0) {
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) (*(u8 *)((u8 *)arg0 + 0xFAA));
        temp_r10 = (*(u8 *)((u8 *)arg0 + 0xFA8));
        temp_r11 = (*(u8 *)((u8 *)arg0 + 0xFA9));
        temp_r9 = (*(u8 *)((u8 *)arg0 + 0xFAB));
        (*(u8 *)((u8 *)arg0 + 0x90)) = temp_r10;
        (*(u8 *)((u8 *)arg0 + 0x91)) = temp_r11;
        (*(u8 *)((u8 *)arg0 + 0x93)) = temp_r9;
        fn_800A270C(arg0, 0x14);
        if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) <= 0) {
            fn_800FE8C0(arg0, 3, 0);
        }
    }
}
