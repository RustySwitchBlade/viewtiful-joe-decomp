#include "game.h"

s32 fn_8009F7C4(s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800E2A84(void);
void fn_8018A744(s32, s32);
void fn_8018B500(s32, s32, s32);
void fn_80190A04(s32, s32, s32, s32, s32);

void fn_8015144C(void *arg0) {
    u8 temp_r31;

    temp_r31 = (*(u8 *)((u8 *)arg0 + 0x90));
    switch ((s32) temp_r31) {
    case 0:
        if (fn_8009F7C4(1) != 0) {
            (*(u8 *)((u8 *)arg0 + 0x91)) = temp_r31;
            (*(u8 *)((u8 *)arg0 + 0x92)) = temp_r31;
            (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
            return;
        }
        return;
    case 1:
        fn_80190A04(arg0, 2, 0, 1, 0);
        if ((s32) (*(u8 *)((u8 *)lbl_803381B0 + 0xC97)) == 1) {
            (*(s32 *)((u8 *)lbl_803381B0 + 0xA8C)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xA8C)) | 0x04000000);
            fn_8018A744(arg0, 0);
            (*(u8 *)((u8 *)lbl_803381B0 + 0xC97)) = 0U;
            (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
            fn_800E2A84();
            fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
            fn_8018B500(0x58, 3, 1);
        }
        break;
    }
}
