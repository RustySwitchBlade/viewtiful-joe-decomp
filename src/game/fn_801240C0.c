#include "game.h"

s32fn_80125A48();

s32 fn_801240C0(s32 arg0, s32 arg1, s16 arg2, s16 arg3) {
    void *temp_r3;

    temp_r3 = fn_80125A48();
    if (temp_r3 == NULL) {
        return 1;
    }
    (*(s32 *)((u8 *)temp_r3 + 0x20)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0x20)) | arg1);
    if (arg1 & 6) {
        (*(u16 *)((u8 *)temp_r3 + 0x4A)) = arg3;
        (*(u16 *)((u8 *)temp_r3 + 0x48)) = arg2;
    }
    if (arg1 & 0x10) {
        (*(u16 *)((u8 *)temp_r3 + 0x42)) = arg2;
    }
    return 0;
}
