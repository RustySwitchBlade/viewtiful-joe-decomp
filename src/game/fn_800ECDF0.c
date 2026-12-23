#include "game.h"

extern u8 lbl_802255A8[];
extern u8 lbl_802255B8[];

void fn_800ECDF0(void *arg0) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x94));
    switch ((s32) temp_r0) {
    case 0x24:
    case 0x1B:
        ((void (**)(void *))lbl_802255A8)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        return;
    case 0x2C:
    case 0x5B:
        ((void (**)(void *))lbl_802255B8)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        return;
    }
}
