#include "game.h"

void fn_800D741C(void) {
    Game *game = lbl_803381B0;
    s32 temp_r11;
    u8 temp_r0;
    void *temp_r10;

    temp_r0 = (*(u8 *)((u8 *)game + 0xAF4));
    (*(u16 *)((u8 *)game + 0x9C4)) = (u16) ((*(u16 *)((u8 *)game + 0x9C4)) + 1);
    if ((s8) temp_r0 != -1) {
        temp_r10 = (u8 *)game + 0x804;
        temp_r11 = ((s8) temp_r0 * 2) + ((s8) (*(u8 *)((u8 *)game + 0xC8D)) << 5);
        *(u16 *)((u8 *)temp_r10 + temp_r11) = *(u16 *)((u8 *)temp_r10 + temp_r11) + 1;
    }
}
