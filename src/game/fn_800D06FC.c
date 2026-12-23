#include "game.h"

void fn_800C5758(s32);
extern u8 lbl_802211E4[];

void fn_800D06FC(void *arg0) {
    register u16 temp_r9 asm("r9");
    register void *temp_r30 asm("r30");

    temp_r30 = arg0 + 0x114;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0xA4)) == 0) {
        if ((s32) (*(u8 *)((u8 *)arg0 + 0xA5)) != 4) {
            (*(s32 *)((u8 *)arg0 + 0x22C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x22C)) | 0x40000);
        }
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 8);
    }
    fn_800C5758(arg0);
    temp_r9 = (*(u16 *)((u8 *)temp_r30 + 0x3A)) - 1;
    (*(u16 *)((u8 *)temp_r30 + 0x3A)) = temp_r9;
    if (temp_r9 & 0x8000) {
        (*(u16 *)((u8 *)temp_r30 + 0x3A)) = 0U;
        ((void (**)(void *))lbl_802211E4)[(*(u8 *)((u8 *)arg0 + 0xA5))](arg0);
    }
}
