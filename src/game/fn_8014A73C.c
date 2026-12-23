#include "game.h"

void fn_8018A744(void *, s32);
void fn_8019CF9C(s32);

void fn_8014A73C(s32 arg0) {
    fn_8018A744(arg0, 0);
    fn_8019CF9C(arg0);
    lbl_803381B0->flagsA90 |= 0x80000;
}
