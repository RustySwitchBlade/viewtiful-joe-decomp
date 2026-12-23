#include "game.h"

void fn_800E4D6C(s32, s32, s32);
void fn_800E4FFC(s32);
extern u8 lbl_80223360[];

void fn_800E4CEC(s32 arg0) {
    fn_800E4D6C(lbl_80223360, (*(s32 *)((u8 *)lbl_803381B0 + 0x580)), 0x817F8000);
    fn_800E4FFC(arg0);
}
