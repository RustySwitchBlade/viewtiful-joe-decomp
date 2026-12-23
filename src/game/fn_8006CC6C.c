#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_8006CC6C(void *arg0) {
    u16 temp_r9;

    temp_r9 = (*(u16 *)((u8 *)arg0 + 0xFAC)) - 0x64;
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = temp_r9;
    fn_800FE8C0(arg0, 3, 0);
}
