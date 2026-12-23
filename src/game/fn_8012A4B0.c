#include "game.h"

s32 fn_801242F0(s32);

s32 fn_8012A4B0(void) {
    s32 temp_r3;

    temp_r3 = fn_801242F0((*(s32 *)((u8 *)lbl_803381B0 + 0x52444)));
    if (!(temp_r3 == 0)) {
    return 0;
    } else {
        (*(s32 *)((u8 *)lbl_803381B0 + 0x52444)) = temp_r3;
        return 1;
    }
}
