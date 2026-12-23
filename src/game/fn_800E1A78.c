#include "game.h"

s32 OSAllocFromHeap(s32, s32);
void OSPanic();
void OSReport();
void memset(s32, s32, s32);
extern u8 lbl_80201CD8[];
extern u8 lbl_80201CF8[];
extern u8 lbl_80201D14[];
extern s32 lbl_803381C0;

s32 fn_800E1A78(s32 arg0, s32 arg1) {
    s32 temp_r31;
    s32 temp_r3;

    temp_r31 = (arg0 + 0x1F) & 0xFFFFFFE0;
    temp_r3 = OSAllocFromHeap(lbl_803381C0, temp_r31);
    if (temp_r3 == 0) {
        OSReport(lbl_80201CD8);
        OSPanic(lbl_80201CF8, 0x17B, lbl_80201CD8);
    } else {
        memset(temp_r3, 0, temp_r31);
    }
    OSReport(lbl_80201D14, temp_r3, temp_r31, arg1);
    return temp_r3;
}
