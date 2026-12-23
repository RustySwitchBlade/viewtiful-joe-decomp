#include "game.h"

s32 OSDisableInterrupts();
void OSRestoreInterrupts(s32);
void fn_80120A6C(s32, s32);

void fn_801209EC(void) {
    s32 temp_r30;

    temp_r30 = OSDisableInterrupts();
    fn_80120A6C(1, 0);
    OSRestoreInterrupts(temp_r30);
}
