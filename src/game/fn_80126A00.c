#include "game.h"

extern u8 lbl_802DE2B4[];

void fn_80126A00(s32 arg0, void *arg1) {
    s32 temp_r3;
    void *temp_r3_2;

    temp_r3 = arg0 * 0x10;
    *(s32 *)(temp_r3 + lbl_802DE2B4) = (*(s32 *)((u8 *)arg1 + 0x0));
    temp_r3_2 = temp_r3 + lbl_802DE2B4;
    (*(s32 *)((u8 *)temp_r3_2 + 0x8)) = (void *) (arg1 + (*(s32 *)((u8 *)arg1 + 0x4)));
    (*(s32 *)((u8 *)temp_r3_2 + 0x4)) = (void *) (arg1 + (*(s32 *)((u8 *)arg1 + 0x8)));
}
