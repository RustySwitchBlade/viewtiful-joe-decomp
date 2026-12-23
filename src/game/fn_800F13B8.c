#include "game.h"

void fn_800FE8C0(void *, s32, s32);

void fn_800F13B8(void *arg0) {
    s32 temp_r11;

    temp_r11 = (*(s32 *)((u8 *)arg0 + 0x8C));
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (temp_r11 | 0x700);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (temp_r11 | 0x710);
        (*(u8 *)((u8 *)arg0 + 0x277)) = 0x40;
    }
    fn_800FE8C0(arg0, 1, 0);
}
