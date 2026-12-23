#include "game.h"

void fn_801238A0(s32, s32);

void fn_801232BC(void *arg0, void *arg1) {
    s32 temp_r9;
    u8 temp_r8;
    void *temp_r7;

    temp_r7 = arg1 + 0x31BA;
    temp_r9 = (*(s32 *)((u8 *)arg1 + 0x3174)) + 2;
    (*(s32 *)((u8 *)arg1 + 0x3174)) = temp_r9;
    temp_r8 = (*(u8 *)((u8 *)arg0 + 0x59));
    *(u8 *)((u8 *)temp_r7 + temp_r8) = (*(u8 *)((u8 *)arg0 + 0x55));
    fn_801238A0(arg0, arg1);
}
