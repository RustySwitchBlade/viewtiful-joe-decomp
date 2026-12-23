#include "game.h"

s32 fn_8018AFE0(void *arg0) {
    if (((s32) (*(u8 *)((u8 *)arg0 + 0x97)) == 3) && ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0)) {
        return 0;
    }
    if (!(!((*(s32 *)((u8 *)arg0 + 0x790)) & 0x01000000) || !((*(s32 *)((u8 *)arg0 + 0x8C)) & 0x80))) {
    return 1;
    } else {
        return 0;
    }
}
