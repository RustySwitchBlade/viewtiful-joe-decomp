#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800F6C88(void *arg0) {
    s32 temp_r9;

    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF) | 0x10);
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0xC8;
    temp_r9 = ((*(s32 *)((u8 *)arg0 + 0x17C)) & 0x7FFFFFFF) | 0x40000000;
    (*(s32 *)((u8 *)arg0 + 0x17C)) = temp_r9;
    fn_800FE8C0(arg0, 1, 0);
}
