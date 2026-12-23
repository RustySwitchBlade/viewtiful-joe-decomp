#include "game.h"

void fn_8009F65C(s32);
void fn_800D75D4(s32);
void fn_8012A368(s32);
void fn_8012A478();
s32 fn_8012A4B0();
void fn_8018A344(s32, s32);

void fn_80164320(void *arg0) {
    if ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) < 0) {
        fn_8012A478();
        if (fn_8012A4B0() != 0) {
            fn_8012A368(0xE);
            fn_800D75D4(0xD);
            lbl_803381B0->flagsA8C |= 0x01000000;
            fn_8009F65C(0);
            fn_8018A344(1, 0);
            (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
        }
    }
}
