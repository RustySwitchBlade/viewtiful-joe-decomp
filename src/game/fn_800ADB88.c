#include "game.h"

extern u8 lbl_8021E3D8[];

void fn_800ADB88(void *arg0) {
    s16 temp_r0;

    ((void (**)(void *))lbl_8021E3D8)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
    temp_r0 = (*(s16 *)((u8 *)arg0 + 0xFAC));
    (*(u16 *)((u8 *)arg0 + 0x9D2)) = 0;
    if (temp_r0 <= 0x5DB) {
        if ((s16) (*(s16 *)((u8 *)arg0 + 0x9B8)) != 2) {
            (*(u16 *)((u8 *)arg0 + 0x9B6)) = 0;
        }
        (*(s16 *)((u8 *)arg0 + 0x9B8)) = 2;
        return;
    }
    if (temp_r0 <= 0xF9F) {
        if ((s16) (*(s16 *)((u8 *)arg0 + 0x9B8)) != 1) {
            (*(u16 *)((u8 *)arg0 + 0x9B6)) = 0;
        }
        (*(s16 *)((u8 *)arg0 + 0x9B8)) = 1;
        return;
    }
    (*(s16 *)((u8 *)arg0 + 0x9B8)) = 0;
}
