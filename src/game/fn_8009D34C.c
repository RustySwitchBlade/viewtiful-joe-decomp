#include "game.h"

void fn_800A270C(s32, s32);
void fn_800FE8C0(s32, s32, s32);

void fn_8009D34C(void *arg0) {
    s32 temp_r9_2;
    s32 temp_r9_3;
    u8 temp_r11;
    void *temp_r10;
    void *temp_r9;

    temp_r9 = arg0 + 0x5E8;
    temp_r10 = (*(s32 *)((u8 *)temp_r9 + 0xC0));
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x90)) != 3) {
        temp_r11 = (*(u8 *)((u8 *)arg0 + 0x95));
        if (((s32) temp_r11 != 4) && ((s16) (*(s16 *)((u8 *)temp_r9 + 0x102)) != 0)) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x830)) != 0xFF) {
                if (temp_r11 <= 1U) {
                    temp_r9_2 = (*(s32 *)((u8 *)temp_r10 + 0x38)) & 0x10000000;
                    if (temp_r9_2 != 0) {
                        fn_800A270C(arg0, (void *)0x32);
                    }
                } else {
                    temp_r9_3 = (*(s32 *)((u8 *)temp_r10 + 0x5C)) & 3;
                    if (temp_r9_3 != 0) {
                        fn_800A270C(arg0, 0x32);
                    }
                }
            }
            if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) <= 0) {
                fn_800FE8C0(arg0, 3, 0);
            }
        }
    }
}
