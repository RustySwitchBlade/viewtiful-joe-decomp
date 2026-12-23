#include "game.h"

void fn_800FA4B4(void *arg0) {
    (*(s32 *)((u8 *)lbl_803381B0 + 0xF8)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xF8)) + (*(s32 *)((u8 *)arg0 + 0x28E8)));
    (*(s32 *)((u8 *)arg0 + 0x28E8)) = 0;
}
