#include "game.h"

void fn_8018A744(s32, s32);
void fn_8019CF9C(s32);

void fn_80158E48(s32 arg0) {
    lbl_802C6280.flags8C |= 0x1000;
    fn_8018A744(arg0, 1);
    (*(s32 *)((u8 *)lbl_803381B0 + 0x124)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0x124)) | 0x02000000);
    fn_8019CF9C(arg0);
}
