#include "game.h"

void fn_80008264(s32, s32);
void fn_80009384(s32);
s32 fn_80009728(s32);
extern void *lbl_80338100;

s32 fn_80008AAC(void) {
    s32 temp_r0;
    s32 temp_r3;

    if (((u32) ((*(s32 *)((u8 *)lbl_80338100 + 0x1C)) - 1) <= 1U) || (temp_r0 = (*(s32 *)((u8 *)lbl_80338100 + 0x20)), ((temp_r0 == 1) != 0)) || (temp_r0 == 2) || (fn_80009384(7), temp_r3 = fn_80009728(0), ((temp_r3 == 0) != 0))) {
        fn_80008264(4, 0);
    } else if (temp_r3 == 1) {
        fn_80008264(0, 0);
    }
    return 0;
}
