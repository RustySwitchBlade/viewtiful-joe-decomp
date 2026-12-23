#include "game.h"

void fn_8009FEC0(s32, s32, s32);
void fn_8012D254(s32);
void fn_8018A344(s32, s32);
void fn_8018A744(s32, s32);
void fn_8019CF9C(s32);

void fn_8012D0D4(void *arg0) {
    register s32 temp_r9 asm("r9");
    register u8 temp_r11 asm("r11");

    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r11) {
    case 0:
        if (!((*(s32 *)((u8 *)lbl_803381B0 + 0x114)) & 0x100000)) {
            temp_r9 = lbl_803381B0->flagsA90 & 0x04000000;
            if (temp_r9 != 0) {
                fn_8018A344(3, 0);
                fn_8009FEC0(9, 3, 4);
                fn_8009FEC0(0x43, 3, 4);
                fn_8009FEC0(0xE, 3, 4);
                fn_8009FEC0(0x52, 3, 4);
                fn_8009FEC0(0x55, 3, 4);
                fn_8009FEC0(0x8A, 3, 4);
                fn_8009FEC0(0xBC, 4, 6);
                fn_8009FEC0(0x1A, 3, 6);
                fn_8009FEC0(0x10, 4, 6);
                (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
                return;
            }
        }
        return;
    case 1:
        if (!(lbl_803381B0->flagsA90 & 0x04000000)) {
            { register u8 next asm("r0"); next = temp_r11 + 1; (*(u8 *)((u8 *)arg0 + 0x91)) = next; }
            return;
        }
        break;
    case 2:
        fn_8012D254(arg0);
        return;
    case 3:
        lbl_803381B0->flagsA90 |= 0x01000000;
        fn_8018A744(arg0, 0);
        (*(s32 *)((u8 *)lbl_803381B0 + 0x114)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0x114)) | 0x100000);
        fn_8019CF9C(arg0);
        break;
    }
}
