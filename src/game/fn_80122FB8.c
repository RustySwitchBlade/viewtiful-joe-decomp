#include "game.h"

void fn_801238E8(s32, s32, s32, s32);
extern u8 lbl_802DB7B4[];

void fn_80122FB8(void *arg0) {
    void *var_r31;

    if ((s16) (*(s16 *)((u8 *)arg0 + 0x16)) != 0) {
        (*(s16 *)((u8 *)arg0 + 0x16)) = 0;
        (*(u16 *)((u8 *)arg0 + 0xA)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xA)) | 1);
    }
    var_r31 = lbl_802DB7B4;
    do {
        if (((s32) (*(u16 *)((u8 *)var_r31 + 0x0)) != 0) && ((s32) (*(u8 *)((u8 *)var_r31 + 0xA)) == 2) && ((s8) (*(u8 *)((u8 *)var_r31 + 0x1D)) == (s16) (*(s16 *)((u8 *)arg0 + 0x2)))) {
            fn_801238E8(arg0 + 0x24, (*(u8 *)((u8 *)var_r31 + 0x1E)) | 0x90, (*(u8 *)((u8 *)var_r31 + 0x1F)), 0);
            (*(u16 *)((u8 *)var_r31 + 0x0)) = 0U;
        }
        var_r31 += 0x20;
    } while ((s32) var_r31 <= (s32) (lbl_802DB7B4 + 0x7E0));
    (*(u16 *)((u8 *)arg0 + 0xA)) = 0U;
    (*(u16 *)((u8 *)arg0 + 0x0)) = (u16) ((*(u16 *)((u8 *)arg0 + 0x0)) & 0xFFEF);
}
