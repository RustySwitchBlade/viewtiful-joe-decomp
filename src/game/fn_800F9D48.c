#include "game.h"

void fn_800F9D48(void *arg0) {
    u8 temp_r10;

    temp_r10 = (*(u8 *)((u8 *)arg0 + 0x7E7));
    (*(u16 *)((u8 *)arg0 + 0x10D6)) = 0;
    (*(u16 *)((u8 *)arg0 + 0x10DC)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x295E)) = 0;
    if ((s32) temp_r10 != 0) {
        if ((s32) (*(u16 *)((u8 *)arg0 + 0x10D4)) > (s32) ((*(u8 *)((u8 *)lbl_803381B0 + 0xED)) + 4)) {
            (*(u16 *)((u8 *)arg0 + 0x10D4)) = 0U;
        }
        if ((s32) (*(u16 *)((u8 *)arg0 + 0x10D2)) > (s32) ((*(u8 *)((u8 *)lbl_803381B0 + 0xEC)) + 4)) {
            (*(u16 *)((u8 *)arg0 + 0x10D2)) = 0U;
        }
    } else {
        if ((u16) (*(u16 *)((u8 *)arg0 + 0x10D4)) > (u8) (*(u8 *)((u8 *)lbl_803381B0 + 0xED))) {
            (*(u16 *)((u8 *)arg0 + 0x10D4)) = (u16) temp_r10;
        }
        if ((u16) (*(u16 *)((u8 *)arg0 + 0x10D2)) > (u8) (*(u8 *)((u8 *)lbl_803381B0 + 0xEC))) {
            (*(u16 *)((u8 *)arg0 + 0x10D2)) = (u16) temp_r10;
        }
    }
}
