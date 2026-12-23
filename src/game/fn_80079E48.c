#include "game.h"

void fn_800A270C(void *, s32);

void fn_80079E48(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_803381B0->value52484);
    if ((s16) (*(s16 *)((u8 *)arg0 + 0x6EA)) != 0) {
        fn_800A270C(arg0, 0x64);
    }
}
