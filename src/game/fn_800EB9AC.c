#include "game.h"

void fn_8019C7CC(s32);

void fn_800EB9AC(void *arg0) {
    register u8 temp_r9 asm("r9");
    s32 temp_r9_2;

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x92));
    if ((s32) temp_r9 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) (temp_r9 + 1);
        (*(u8 *)((u8 *)arg0 + 0x277)) = 0xC8U;
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x10);
        return;
    }
    temp_r9_2 = (*(u8 *)((u8 *)arg0 + 0x277)) - 8;
    (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9_2;
    if ((u8) temp_r9_2 <= 7U) {
        fn_8019C7CC(arg0);
    }
}
