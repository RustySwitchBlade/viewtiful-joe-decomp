#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_8007200C(s32 arg0) {
    s32 temp_r0;
    s32 temp_r9_2;
    s32 temp_r9_3;
    void *temp_r9;

    temp_r9 = arg0 + 0x5E8;
    if ((s16) (*(s16 *)((u8 *)temp_r9 + 0x102)) != 0) {
        temp_r0 = (*(s32 *)((u8 *)(*(s32 *)((u8 *)temp_r9 + 0xC0)) + 0x38));
        temp_r9_2 = temp_r0 & 0x880;
        if (temp_r9_2 != 0) {
            fn_800FE8C0(arg0, 2, 7);
            return;
        }
        temp_r9_3 = temp_r0 & 0x40;
        if (temp_r9_3 != 0) {
            fn_800FE8C0(arg0, 2, 6);
            return;
        }
        if (temp_r0 & 0x10) {
            fn_800FE8C0(arg0, 2, 5);
            return;
        }
        fn_800FE8C0(arg0, 2, 4);
    }
}
