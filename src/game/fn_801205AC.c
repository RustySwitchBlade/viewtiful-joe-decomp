#include "game.h"

s32 OSDisableInterrupts();
void OSRestoreInterrupts(s32);
s32 fn_80120604(s32, s32, s32);

s32 fn_801205AC(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r28;
    s32 temp_r30;

    temp_r28 = OSDisableInterrupts();
    temp_r30 = fn_80120604(arg0, arg1, arg2);
    OSRestoreInterrupts(temp_r28);
    return temp_r30;
}
