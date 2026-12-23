#include "game.h"

void fn_800A3E34(s32, s32, s32, s32, s32, s32);
s32 fn_800E348C(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);

void fn_80069BE0(void *arg0) {
    fn_800A3E34(arg0, 0x7530, 1, 0, 0, 0);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x10100000);
    fn_800E348C(arg0, 1, 0, 0, 0);
    fn_800E36CC(arg0);
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
