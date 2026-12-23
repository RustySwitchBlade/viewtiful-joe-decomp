#include "game.h"

s32 memset();
extern u8 lbl_80261D80[];
extern u8 lbl_80261D98[];
extern u8 lbl_80261DC4[];
extern u8 lbl_80263044[];
extern u8 lbl_802630A0[];
extern u8 lbl_802630C0[];
extern u8 lbl_802632C0[];

void fn_8000A8D8(void) {
    memset(lbl_80261D80, 0, 0x18);
    memset(lbl_80261DC4, 0, 0x1280);
    memset(lbl_80261D98, 0, 0x2C);
    memset(lbl_802632C0, 0, 0x60);
    memset(lbl_80263044, 0, 0x40);
    memset(lbl_802630C0, 0, 0x200);
    memset(lbl_802630A0, 0, 0x20);
}
