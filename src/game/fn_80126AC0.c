#include "game.h"

void *fn_80126A70();
s8 fn_80126B14(s32, s32, s32);

s8 fn_80126AC0(s32 arg0, s32 arg1) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)fn_80126A70() + 0x6));
    if ((s8) temp_r0 < 0) {
        return fn_80126B14(arg0, arg1, 0);
    }
    return (s8) temp_r0;
}
