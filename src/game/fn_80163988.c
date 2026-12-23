#include "game.h"

void fn_8018A744(void *, s32);
void fn_8019CF9C(s32);

void fn_80163988(s32 arg0) {
    fn_8018A744(arg0, 0);
    (*(s32 *)((u8 *)lbl_803381B0 + 0x128)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0x128)) | 0x8000);
    fn_8019CF9C(arg0);
}
