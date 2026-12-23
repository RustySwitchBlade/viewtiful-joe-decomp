#include "game.h"

void fn_8009F65C(s32);
void fn_800F46B0(s32, s32);
void fn_8018B180(s32, s32);
void fn_8019CF9C(s32);

void fn_8014D014(void *arg0) {
    s32 temp_r9;

    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x10000000) {
        fn_8019CF9C(arg0);
        return;
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x90)) == 0) {
        temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) & 0x100000;
        if (temp_r9 != 0) {
            fn_8009F65C(1);
            fn_8018B180(0x100, 1);
            fn_800F46B0(0xCD, 1);
            (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
        }
    }
}
