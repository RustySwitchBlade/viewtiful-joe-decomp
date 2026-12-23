#include "game.h"

void fn_80134E14(s32);
void fn_8018A344(s32, s32);
void fn_8018A744(s32, s32);

void fn_80134D34(void *arg0) {
    register u8 temp_r11 asm("r11");

    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r11) {
    case 0:
        if ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) < 0) {
            { register u8 next asm("r0"); next = temp_r11 + 1; (*(u8 *)((u8 *)arg0 + 0x91)) = next; }
            fn_8018A344(1, 0);
            (*(s32 *)((u8 *)lbl_803381B0 + 0xA98)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xA98)) | 0x1000);
            return;
        }
        return;
    case 1:
        fn_80134E14(arg0);
        return;
    case 2:
        fn_8018A744(arg0, 0);
        (*(u8 *)((u8 *)lbl_803381B0 + 0xC97)) = 1;
        (*(u8 *)((u8 *)lbl_803381B0 + 0x159)) = (s8) ((*(u8 *)((u8 *)lbl_803381B0 + 0xC8D)) + 1);
        (*(u8 *)((u8 *)lbl_803381B0 + 0x158)) = 0;
        (*(s32 *)((u8 *)arg0 + 0x8C)) = 0;
        (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
        break;
    }
}
