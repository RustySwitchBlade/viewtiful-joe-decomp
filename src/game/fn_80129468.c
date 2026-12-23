#include "game.h"

void fn_800C2610();
extern u8 lbl_802061D0[];
extern u8 lbl_802061F4[];
extern u8 lbl_80206218[];

void fn_80129468(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    fn_800C2610(arg2, arg3, 0, 1, lbl_802061D0, (*(s32 *)((u8 *)arg1 + 0x3D0)));
    fn_800C2610(arg2, arg3 + 0xE, 0, 1, lbl_802061F4, (*(s32 *)((u8 *)arg1 + 0x3D4)));
    fn_800C2610(arg2, arg3 + 0x1C, 0, 1, lbl_80206218, (*(s32 *)((u8 *)arg1 + 0x3D8)));
}
