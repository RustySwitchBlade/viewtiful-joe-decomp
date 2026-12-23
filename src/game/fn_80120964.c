#include "game.h"

s32 OSDisableInterrupts();
void OSRestoreInterrupts(s32);
s32 fn_801209AC(s32, s32);

s32 fn_80120964(void) {
    s32 temp_r29;
    s32 temp_r30;

    temp_r29 = OSDisableInterrupts();
    temp_r30 = fn_801209AC(0x100, 0);
    OSRestoreInterrupts(temp_r29);
    return temp_r30;
}
