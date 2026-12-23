#include "game.h"

void fn_800DD9A0(s32, s32);
extern u8 lbl_8021EB70[];
extern u8 lbl_8021EDBC[];
extern u8 lbl_8021EDF4[];
extern u8 lbl_8021EE2C[];
extern u8 lbl_8021EE64[];
extern u8 lbl_8021EE9C[];
extern u8 lbl_8021EED4[];
extern u8 lbl_8021EF0C[];
extern u8 lbl_8021EF44[];

void fn_800B91B8(void *arg0) {
    fn_800DD9A0(arg0, lbl_8021EDBC);
    fn_800DD9A0(arg0, lbl_8021EDF4);
    fn_800DD9A0(arg0, lbl_8021EE2C);
    fn_800DD9A0(arg0, lbl_8021EE64);
    fn_800DD9A0(arg0, lbl_8021EE9C);
    fn_800DD9A0(arg0, lbl_8021EED4);
    fn_800DD9A0(arg0, lbl_8021EF0C);
    fn_800DD9A0(arg0, lbl_8021EF44);
    ((void (**)(void *))lbl_8021EB70)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
}
