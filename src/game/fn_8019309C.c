#include "game.h"

void fn_8019CF9C(s32);
extern u8 lbl_8024A520[];

void fn_8019309C(void *arg0) {
    if (((*(s32 *)((u8 *)lbl_803381B0 + 0x100)) & 0x10000000) || (lbl_803381B0->flagsA8C & 0x4000)) {
        fn_8019CF9C(arg0);
        return;
    }
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) & 0x40) {
        ((void (**)(void *))lbl_8024A520)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    }
}
