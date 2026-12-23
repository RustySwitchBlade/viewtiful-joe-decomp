#include "game.h"

void fn_800FE634(void *arg0, s16 arg1) {
    if (arg1 == 0) {
        (*(u16 *)((u8 *)arg0 + 0x10D6)) = arg1;
        (*(u8 *)((u8 *)arg0 + 0x295E)) = 0;
        (*(u16 *)((u8 *)arg0 + 0x10DC)) = arg1;
        (*(u8 *)((u8 *)arg0 + 0x10EA)) = 0;
    }
    (*(u8 *)((u8 *)lbl_803381B0 + 0x1EFB)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x10E6)) = 0;
}
