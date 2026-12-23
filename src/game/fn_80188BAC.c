#include "game.h"

s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8018A344(s32, s32);
void fn_8019CF9C();

void fn_80188BAC(void *arg0) {
    if (((s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xC8C)) & 0xFFFF0000) == 0x03000000) && !((*(s32 *)((u8 *)lbl_803381B0 + 0x124)) & 0x10)) {
        fn_8019CF9C();
        return;
    }
    (*(s32 *)((u8 *)arg0 + 0x198)) = fn_800E28FC(0x04000000, 0, 0xFF, 1, 0);
    fn_8018A344(1, 0);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
