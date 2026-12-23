#include "game.h"

void memset(s32, s32, s32);

void fn_801202D4(void *arg0) {
    memset((*(s32 *)((u8 *)arg0 + 0x0)), 0, 0x280);
    memset((*(s32 *)((u8 *)arg0 + 0x4)), 0, 0x280);
    memset((*(s32 *)((u8 *)arg0 + 0x8)), 0, 0x280);
}
