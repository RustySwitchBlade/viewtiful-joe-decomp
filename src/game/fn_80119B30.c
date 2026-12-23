#include "game.h"

void memset();
extern u8 lbl_802D0C00[];
extern void *lbl_80338100;
extern u8 *lbl_8033822C;

void fn_80119B30(void) {
    u8 *held;
    lbl_8033822C = lbl_802D0C00;
    memset(lbl_802D0C00, 0, 0x10);
    held = lbl_80338100;
    held[2] = 0;
    held[1] = 0;
    held[0] = 0;
    ((u8 *)lbl_80338100)[3] = 0;
    *(s32 *)((u8 *)lbl_80338100 + 4) = -1;
}
