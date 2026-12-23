#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_80074E34(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x95)) & 0x80;
    if (temp_r9 == 0) {
        fn_800FE8C0(arg0, 3, 0);
    }
}
