#include "game.h"

void fn_801249FC(void *arg0) {
    if (((s32) (*(u8 *)((u8 *)arg0 + 0x24)) == 0) && ((s32) (*(u8 *)((u8 *)arg0 + 0x96)) == 0) && ((s32) (*(u8 *)((u8 *)arg0 + 0x98)) == 0)) {
        (*(u16 *)((u8 *)arg0 + 0x0)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x0)) & 0x7FFF);
    }
}
