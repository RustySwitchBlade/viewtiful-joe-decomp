#include "game.h"

void fn_800D75D4(s32);

void fn_800FA450(void *arg0, s32 arg1) {
    if ((arg1 != 0) && !(lbl_803381B0->flagsA70 & 0x08000000)) {
        (*(u16 *)((u8 *)arg0 + 0x28F6)) = 0x708;
        (*(u16 *)((u8 *)arg0 + 0x28EC)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x28EC)) + arg1);
        if ((s32) (*(u16 *)((u8 *)arg0 + 0x28F4)) == 0) {
            (*(u16 *)((u8 *)arg0 + 0x28F4)) = 1U;
        }
        fn_800D75D4(3);
    }
}
