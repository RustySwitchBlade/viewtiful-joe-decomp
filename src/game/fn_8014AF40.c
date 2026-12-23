#include "game.h"

void fn_801208B0(s32);
s32 fn_8012A0C4(s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

void fn_8014AF40(void *arg0) {
    if (fn_8012A0C4(1, 0x24) != 0) {
        fn_801208B0((*(s32 *)((u8 *)arg0 + 0x1C0)));
    }
    lbl_803381B0->flagsA90 |= 0x40000;
    fn_8018A744(arg0, 0);
    fn_8019CF9C(arg0);
}
