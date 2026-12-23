#include "game.h"

s32 OSDisableInterrupts();
void OSRestoreInterrupts(s32);
s32 fn_80120514(s32, s32, s32, s32);

s32 fn_801204B4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r29;
    s32 temp_r30;

    temp_r29 = OSDisableInterrupts();
    temp_r30 = fn_80120514(arg0, arg1, arg2, arg3);
    OSRestoreInterrupts(temp_r29);
    return temp_r30;
}
