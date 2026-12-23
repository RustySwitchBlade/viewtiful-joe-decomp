#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_80060250(void *arg0) {
    void *temp_r11;

    temp_r11 = arg0 + 0x5E8;
    if ((u32) ((*(u8 *)((u8 *)arg0 + 0x95)) - 3) > 0xCU) {
        if (((s16) (*(s16 *)((u8 *)temp_r11 + 0x102)) != 0) || (((s16) (*(s16 *)((u8 *)temp_r11 + 0x100)) != 0) && ((s32) (*(u8 *)((u8 *)arg0 + 0x797)) == 0))) {
            fn_800FE8C0(arg0, 3, 0);
        }
    } else if ((s16) (*(s16 *)((u8 *)temp_r11 + 0x102)) != 0) {
        if ((*(s32 *)((u8 *)(*(s32 *)((u8 *)temp_r11 + 0xC0)) + 0x38)) & 0x10) {
            fn_800FE8C0(arg0, 2, 5);
            return;
        }
        fn_800FE8C0(arg0, 2, 4);
    }
}
