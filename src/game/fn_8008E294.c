#include "game.h"

void fn_800A3E34(void *, s32, s32, s32, s32, s32);

void fn_8008E294(void *arg0) {
    fn_800A3E34(arg0, 0x7530, 1, 0, 0, 0);
    (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x17C)) & 0x8FFFFFFF);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
