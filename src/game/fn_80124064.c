#include "game.h"

s32 OSDisableInterrupts();
void OSRestoreInterrupts(s32);
void fn_801240C0(s32, s32, s32, s32);

s32 fn_80124064(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r30;

    temp_r30 = OSDisableInterrupts();
    fn_801240C0(arg0, arg1, arg2, arg3);
    OSRestoreInterrupts(temp_r30);
    return 0;
}
