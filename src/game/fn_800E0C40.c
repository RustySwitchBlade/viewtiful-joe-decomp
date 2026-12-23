#include "game.h"

s32 fn_8000ACA4(const char* path, void* buffer, s32 address, s32 async);

extern char lbl_80201AD0[]; /* "data/title00.dat" */
extern u32 lbl_802D95D0[];
extern volatile s32 lbl_803381A4;

void fn_800E0C40(void) {
    lbl_803381B0->unk580 = (void*)0x808D0000;
    lbl_803381B0->unk584 = lbl_802D95D0[0];
    lbl_803381A4 = fn_8000ACA4(lbl_80201AD0, (void*)0x811F8000, 0x600000, 1);
}
