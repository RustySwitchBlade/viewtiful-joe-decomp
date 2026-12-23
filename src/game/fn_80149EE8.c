#include "game.h"

void fn_80149FBC(s32);
void fn_8014A04C(s32);
void fn_8014A064(s32);
void fn_8018A344(s32, s32);
void fn_8018A744(s32, s32);

void fn_80149EE8(void *arg0) {
    register s32 temp_r9 asm("r9");
    register u8 temp_r11 asm("r11");

    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r11) {
    case 0:
        temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) & 0x10000000;
        if (temp_r9 != 0) {
            { register u8 next asm("r0"); next = temp_r11 + 1; (*(u8 *)((u8 *)arg0 + 0x91)) = next; }
            fn_8018A344(0, 0);
            return;
        }
        return;
    case 1:
        fn_80149FBC(arg0);
        fn_8014A04C(arg0);
        fn_8014A064(arg0);
        return;
    case 2:
        fn_8018A744(arg0, 0);
        (*(s32 *)((u8 *)arg0 + 0x8C)) = 0;
        (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
        (*(u8 *)((u8 *)lbl_803381B0 + 0xC97)) = 1;
        (*(u8 *)((u8 *)lbl_803381B0 + 0x159)) = (u8) ((*(u8 *)((u8 *)lbl_803381B0 + 0x159)) + 1);
        break;
    }
}
