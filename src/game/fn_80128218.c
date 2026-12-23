#include "game.h"

extern u8 lbl_80205A74[];
extern u8 lbl_80205A78[];
void fn_800C2610(s32, s32, s32, s32, void *, ...);

void fn_80128218(u8 *p, s32 x, s32 y) {
    s32 row;
    s32 column;
    u16 flags;

    if (p[1] == 1) flags = *(u16 *)(p + 0x5E);
    else flags = *(u16 *)(p + 0x6C);
    if (flags & 0x8000) return;
    row = (s8)p[0x28];
    if (row > 13) {
        row -= 14;
        column = 0x27;
    } else {
        column = 0x12;
    }
    if (p[1] == 1) column += 3;
    x += column * 8;
    y += row * 14;
    fn_800C2610(x, y, 4, 1, lbl_80205A74);
    fn_800C2610(x + 0xA0, y, 4, 1, lbl_80205A78);
}
