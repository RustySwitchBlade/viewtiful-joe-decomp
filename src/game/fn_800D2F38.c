#include "game.h"

void fn_800C5758(s32);
void fn_800D3120(s32);
extern f32 lbl_80201278[];

void fn_800D2F38(void *arg0) {
    void *temp_r11;

    temp_r11 = arg0 + 0x114;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0xA4)) == 0) {
        if ((s16) (*(s16 *)((u8 *)temp_r11 + 0xC)) != 0) {
            (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 0x1000);
            (*(s16 *)((u8 *)temp_r11 + 0xC)) = (s16) ((u16) (*(s16 *)((u8 *)temp_r11 + 0xC)) - 1);
            return;
        }
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) & 0xFFFFEFFF);
        (*(u8 *)((u8 *)arg0 + 0xA5)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xA5)) + 1);
        goto block_4;
    }
block_4:
    if (((*(f32 *)((u8 *)arg0 + 0x44)) <= lbl_80201278[0])) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
        fn_800D3120(arg0);
    }
    fn_800C5758(arg0);
}
