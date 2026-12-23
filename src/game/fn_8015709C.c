#include "game.h"

void fn_8018A220(s32, s32, s32, f32, f32, f32);
void fn_8019CF9C(s32);

void fn_8015709C(s32 arg0) {
    lbl_803381B0->flagsA80 |= 0xC000; lbl_803381B0->flagsA80 |= 0xF0000;
    fn_8018A220(2, 2, 0, 0.0f, 0.0f, 0.0f);
    fn_8019CF9C(arg0);
}
