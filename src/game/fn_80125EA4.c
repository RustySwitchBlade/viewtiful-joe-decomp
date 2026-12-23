#include "game.h"

void fn_80122A08(s32);
void fn_80124130(s32);
extern u8 lbl_802D95C0[];

void fn_80125EA4(void) {
    u8 *base = lbl_802D95C0;
    (*(u16 *)(base + 0x24)) = (u16) ((*(u16 *)(base + 0x24)) | 0x20);
    fn_80124130(3);
    fn_80122A08(3);
}
