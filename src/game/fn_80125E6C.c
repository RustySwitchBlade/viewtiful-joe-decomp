#include "game.h"

void fn_80124154(s32);
extern u8 lbl_802D95C0[];

void fn_80125E6C(void) {
    u8 *base = lbl_802D95C0;
    (*(u16 *)(base + 0x24)) = (u16) ((*(u16 *)(base + 0x24)) | 0x10);
    fn_80124154(3);
}
