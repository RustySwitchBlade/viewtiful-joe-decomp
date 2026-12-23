#include "game.h"

void fn_8019CF9C(s32);
extern u8 lbl_802438AC[];

void fn_80159458(void *arg0) {
    s32 temp_r9;
    void *temp_r30;

    temp_r30 = (*(s32 *)((u8 *)arg0 + 0xD8));
    temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0x124)) & 0x04000000;
    if (temp_r9 != 0) {
        fn_8019CF9C(arg0);
        return;
    }
    ((void (**)(void *))lbl_802438AC)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    if ((temp_r30 != NULL) && ((s16) (*(s16 *)((u8 *)arg0 + 0x1A0)) == 0)) {
        (*(s16 *)((u8 *)temp_r30 + 0xD8)) = (u16) ((*(u16 *)((u8 *)temp_r30 + 0xD8)) | 0x100);
    }
}
