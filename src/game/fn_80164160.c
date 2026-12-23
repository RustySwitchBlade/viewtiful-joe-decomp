#include "game.h"

void fn_80190A04(void *, s32, s32, s32, s32);

void fn_80164160(void *arg0) {
    register u8 temp_r9 asm("r9");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x90));
    switch ((s32) temp_r9) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) (temp_r9 + 1);
        (*(u8 *)((u8 *)arg0 + 0x91)) = 2;
        return;
    case 1:
        fn_80190A04(arg0, 4, 0, 0xFF, 0);
        return;
    }
}
