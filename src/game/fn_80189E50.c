#include "game.h"

s32 fn_800DE5C4(s32, s32, s32, s32, s32);

s32 fn_80189E50(s32 arg0, s32 arg1) {
    s32 temp_r3;
    s32 temp_r9;
    void *temp_r6;

    temp_r3 = arg0 * 0x60;
    temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0x1DDC));
    temp_r6 = temp_r9 + temp_r3;
    if (!((s32) *(s32 *)((u8 *)temp_r9 + temp_r3) != 0)) {
    return 0;
    } else {
        return fn_800DE5C4(arg1, (*(s32 *)((u8 *)temp_r6 + 0x2C)), temp_r6 + 4, temp_r6 + 0x10, temp_r6 + 0x1C);
    }
}
