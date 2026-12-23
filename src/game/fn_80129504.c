#include "game.h"

void fn_800C2610();
extern u8 lbl_8020623C[];
extern u8 lbl_80206260[];
extern u8 lbl_80206284[];
extern u8 lbl_802062A8[];
extern u8 lbl_802062CC[];
extern u8 lbl_802062F0[];
extern u8 lbl_80206314[];
extern u8 lbl_80206338[];
extern u8 lbl_8020635C[];

void fn_80129504(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    fn_800C2610(arg2, arg3, 0, 1, lbl_8020623C, (*(s32 *)((u8 *)arg1 + 0x418)));
    fn_800C2610(arg2, arg3 + 0xE, 0, 1, lbl_80206260, (*(s32 *)((u8 *)arg1 + 0x41C)));
    fn_800C2610(arg2, arg3 + 0x1C, 0, 1, lbl_80206284, (*(s32 *)((u8 *)arg1 + 0x420)));
    fn_800C2610(arg2, arg3 + 0x2A, 0, 1, lbl_802062A8, (*(s32 *)((u8 *)arg1 + 0x424)));
    fn_800C2610(arg2, arg3 + 0x38, 0, 1, lbl_802062CC, (*(s32 *)((u8 *)arg1 + 0x428)));
    fn_800C2610(arg2, arg3 + 0x46, 0, 1, lbl_802062F0, (*(s32 *)((u8 *)arg1 + 0x42C)));
    fn_800C2610(arg2, arg3 + 0x54, 0, 1, lbl_80206314, (*(s32 *)((u8 *)arg1 + 0x430)));
    fn_800C2610(arg2, arg3 + 0x62, 0, 1, lbl_80206338, (*(s32 *)((u8 *)arg1 + 0x434)));
    fn_800C2610(arg2, arg3 + 0x70, 0, 1, lbl_8020635C, (*(s32 *)((u8 *)arg1 + 0x438)));
}
