#include "game.h"

void fn_8018CA28(void *, s32, void *, void *, s32);
extern u8 lbl_80240AE8[];
extern u8 lbl_80240B10[];

void fn_8014E7F0(void *arg0) {
    fn_8018CA28(arg0, 0, lbl_80240B10, lbl_80240AE8, 1);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
