#include "game.h"

s32 fn_80114120(void);
void fn_8018A344(s32, s32);
void fn_8018A744(s32, s32);
void fn_8019CAC0(s32);
void fn_8019CF9C(s32);

s32 fn_80191928(void *arg0, s8 arg1, s8 arg2) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r0) {
    case 0:
        fn_8018A744(arg0, 0);
        fn_8018A344(3, 3);
        fn_8019CAC0((*(s32 *)((u8 *)arg0 + 0x158)));
        (*(s32 *)((u8 *)lbl_803381B0 + 0xA80)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xA80)) | 0xF0000 | 0x8040);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        if (!((*(s32 *)((u8 *)lbl_803381B0 + 0xA74)) & 0x04000000)) {
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        case 2:
            if (fn_80114120() != 0) {
                (*(u8 *)((u8 *)lbl_803381B0 + 0xC97)) = 1;
                (*(u8 *)((u8 *)lbl_803381B0 + 0x158)) = arg1;
                (*(u8 *)((u8 *)lbl_803381B0 + 0x159)) = arg2;
                fn_8019CF9C(arg0);
                return 1;
            }
            goto block_11;
        }
block_11:
    default:
        return 0;
    }
}
