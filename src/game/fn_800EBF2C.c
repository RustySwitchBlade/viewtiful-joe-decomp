#include "game.h"

void fn_800E36CC();
void fn_8019C7CC();

void fn_800EBF2C(void *arg0) {
    register s8 temp_r11 asm("r11");

    (*(f32 *)((u8 *)arg0 + 0x100)) = (f32) lbl_803381B0->value52478;
    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x277)) - 8;
    (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r11;
    if (temp_r11 <= 7U) {
        fn_8019C7CC();
        return;
    }
    fn_800E36CC();
}
