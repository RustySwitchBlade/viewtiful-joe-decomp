#include "game.h"

void *fn_801268AC(s32);

s32 fn_80120900(s16 arg0, s32 arg1, s16 arg2) {
    void *temp_r3;

    temp_r3 = fn_801268AC(arg0);
    if (!(temp_r3 != NULL)) {
    return 1;
    } else {
        __asm__ volatile("" ::: "memory");
        (*(u16 *)((u8 *)temp_r3 + 0x0)) = 1;
        (*(u8 *)((u8 *)temp_r3 + 0x4)) = 3;
        (*(u16 *)((u8 *)temp_r3 + 0x6)) = arg0;
        (*(s32 *)((u8 *)temp_r3 + 0xC)) = arg1;
        (*(u16 *)((u8 *)temp_r3 + 0x16)) = arg2;
        return 0;
    }
}
