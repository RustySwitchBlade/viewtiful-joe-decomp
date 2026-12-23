#include "game.h"

s32 fn_80071E88(s32);
void fn_800FE8C0(s32, s32, s32);

void fn_80071D48(void *arg0) {
    register u8 temp_r9 asm("r9");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r9) {
    case 0:
        { register u8 next asm("r0"); next = temp_r9 + 1; (*(u8 *)((u8 *)arg0 + 0x92)) = next; }
        break;
    case 1:
        if (fn_80071E88(arg0) != 0) {
            fn_800FE8C0(arg0, 1, 1);
        }
        break;
    }
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x2710;
}
