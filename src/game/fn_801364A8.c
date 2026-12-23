#include "game.h"

void fn_80189580(void *, s32, s32);
s32 fn_8018B66C(s8);

void fn_801364A8(void *arg0) {
    if (((*(s32 *)((u8 *)lbl_803381B0 + 0x100)) & 0x40000000) || (fn_8018B66C((s8) (*(u8 *)((u8 *)lbl_803381B0 + 0x160))) != 0)) {
        fn_80189580(arg0, 1, 1);
        return;
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
