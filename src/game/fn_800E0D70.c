#include "game.h"

s32 fn_8000ACA4(const char* path, void* buffer, s32 address, s32 async);

extern char lbl_80201AE4[]; /* "data/option.dat" */
extern volatile s32 lbl_803381A8;

void fn_800E0D70(void) {
    lbl_803381B0->unk580 = (void*)0x808D0000;
    lbl_803381A8 = fn_8000ACA4(lbl_80201AE4, (void*)0x811F8000, 0x600000, 1);
}
