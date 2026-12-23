#include "game.h"

void fn_800A3E34(void *, s32, s32, s32, s32, s32);

void fn_800A7BA0(void *arg0) {
    u8 *entity = (u8 *)arg0;
    s32 flags;

    fn_800A3E34(arg0, 0x7530, 1, 0, 0, 0);
    flags = *(s32 *)(entity + 0x8c);
    flags &= ~(7 << 8);
    flags &= ~(3 << 12);
    flags |= 0x10000;
    flags &= ~4;
    *(s32 *)(entity + 0x8c) = flags;
    *(u8 *)(entity + 0x90) += 1;
}
