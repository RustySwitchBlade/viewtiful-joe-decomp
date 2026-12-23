#include "game.h"

void fn_801238A0(s32, s32);

void fn_80123598(void *arg0, void *arg1) {
    u8 temp_r8;
    u8 temp_r9;
    void *temp_r6;
    void *temp_r7;

    temp_r7 = arg1 + 0x31FA;
    temp_r6 = arg1 + 0x320A;
    (*(s32 *)((u8 *)arg1 + 0x3174)) = (s32) ((*(s32 *)((u8 *)arg1 + 0x3174)) + 3);
    temp_r8 = (*(u8 *)((u8 *)arg0 + 0x59));
    *(u8 *)((u8 *)temp_r7 + temp_r8) = (*(u8 *)((u8 *)arg0 + 0x55));
    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x59));
    *(u8 *)((u8 *)temp_r6 + temp_r9) = (*(u8 *)((u8 *)arg0 + 0x56));
    fn_801238A0(arg0, arg1);
}
