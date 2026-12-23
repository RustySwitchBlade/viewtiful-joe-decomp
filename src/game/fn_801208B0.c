#include "game.h"

s32 OSDisableInterrupts();
void OSRestoreInterrupts(s32);
s32 fn_80120900(s32, s32, s32);

s32 fn_801208B0(s32 arg0) {
    s32 temp_r29;
    s32 temp_r30;

    temp_r29 = OSDisableInterrupts();
    temp_r30 = fn_80120900(0, arg0, 0);
    OSRestoreInterrupts(temp_r29);
    return temp_r30;
}
