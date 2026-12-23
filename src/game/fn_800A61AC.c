#include "game.h"

void fn_800A270C(s32, s32);
void fn_800F947C(s32, s32, s32);
void fn_800FA450(s32, s32);
void fn_800FE8C0(s32, s32, s32);

void fn_800A61AC(void *arg0) {
    s32 temp_r0;
    void *temp_r30;

    temp_r30 = arg0 + 0x5E8;
    if (((s32) (*(u8 *)((u8 *)arg0 + 0x90)) != 3) && ((s16) (*(s16 *)((u8 *)temp_r30 + 0x102)) != 0)) {
        fn_800A270C(arg0, 0x64);
        if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) < 0) {
            fn_800FA450(((u8 *)&lbl_802C6280), 1);
            fn_800F947C(0, arg0 + 0x60, 0);
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
            return;
        }
        if ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x20) {
            (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) (*(u8 *)((u8 *)arg0 + 0xFA8));
            (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) (*(u8 *)((u8 *)arg0 + 0xFA9));
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) (*(u8 *)((u8 *)arg0 + 0xFAA));
            (*(u8 *)((u8 *)arg0 + 0x93)) = (u8) (*(u8 *)((u8 *)arg0 + 0xFAB));
            (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
            return;
        }
        if ((lbl_803381B0->flagsAA4 & 0x40000000) || ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) != 0)) {
            temp_r0 = (*(s32 *)((u8 *)(*(s32 *)((u8 *)temp_r30 + 0xC0)) + 0x38));
            if (temp_r0 & 0x40) {
                fn_800FE8C0(arg0, 2, 6);
                return;
            }
            if (temp_r0 & 0x10) {
                fn_800FE8C0(arg0, 2, 5);
                return;
            }
            fn_800FE8C0(arg0, 2, 4);
        }
    }
}
