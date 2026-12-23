#include "game.h"

void fn_8012A260(s32);
void fn_8012A4B0();

void fn_80189BDC(void) {
    fn_8012A4B0();
    fn_8012A260(0);
    fn_8012A260(1);
    (*(u8 *)((u8 *)lbl_803381B0 + 0xC97)) = 1;
    (*(u8 *)((u8 *)lbl_803381B0 + 0x159)) = (u8) ((*(u8 *)((u8 *)lbl_803381B0 + 0x159)) + 1);
}
