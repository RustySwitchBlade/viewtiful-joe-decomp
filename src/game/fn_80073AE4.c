#include "game.h"

void fn_800FE8C0(void *, s32, s32);

void fn_80073AE4(void *arg0) {
    u8 temp_r9;

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x94));
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    switch ((s32) temp_r9) {
    case 48:
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = 0x10;
        fn_800FE8C0(arg0, 1, 1);
        break;
    case 49:
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = 0x10;
        fn_800FE8C0(arg0, 1, 2);
        break;
    }
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x2710;
}
