#include "game.h"

s32 OSDisableInterrupts();
void OSRestoreInterrupts(s32);
void SYNMidiInput(s32, s32);

void fn_801238A0(s32 arg0, s32 arg1) {
    s32 temp_r28;

    temp_r28 = OSDisableInterrupts();
    SYNMidiInput(arg1 + 0x24, arg0 + 0x54);
    OSRestoreInterrupts(temp_r28);
}
