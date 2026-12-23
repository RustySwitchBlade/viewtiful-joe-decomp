#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_8005198C(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFEFF8FF);
    fn_800FE8C0(arg0, 1, 0);
}
