#include "game.h"

void fn_801230C4(s32, s32);

void fn_80122F68(void *arg0, void *arg1) {
    register s8 temp_r7 asm("r7");
    s8 temp_r9_2;
    register u8 temp_r10 asm("r10");
    register u8 temp_r9 asm("r9");
    register void *temp_r8 asm("r8");
    void *temp_r8_2;

    temp_r8 = (*(s32 *)((u8 *)arg1 + 0x3174));
    temp_r9 = (*(u8 *)((u8 *)temp_r8 + 0x0));
    (*(u8 *)((u8 *)arg0 + 0x54)) = temp_r9;
    temp_r7 = temp_r9 & 0xF;
    temp_r9_2 = temp_r9 & 0xF0;
    (*(u8 *)((u8 *)arg0 + 0x55)) = (u8) (*(u8 *)((u8 *)temp_r8 + 0x1));
    temp_r8_2 = temp_r8 + 1;
    temp_r10 = (*(u8 *)((u8 *)temp_r8_2 + 0x1));
    (*(u8 *)((u8 *)arg0 + 0x58)) = temp_r9_2;
    (*(u8 *)((u8 *)arg0 + 0x56)) = temp_r10;
    (*(u8 *)((u8 *)arg0 + 0x59)) = temp_r7;
    fn_801230C4(arg0, arg1);
}
