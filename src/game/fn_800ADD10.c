#include "game.h"

void fn_800FE8C0(void *, s32, s32);

s32 fn_800ADD10(void *arg0) {

    if ((*(s32 *)((u8 *)arg0 + 0x178)) & 0x100) {
        fn_800FE8C0(arg0, 1, 0x10);
        return 1;
    }
    return 0;
}
