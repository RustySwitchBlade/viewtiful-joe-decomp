#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
void SYNMidiInput(void *, u8 *);

void fn_801238E8(void *synth, u8 status, u8 first, u8 second)
{
    u8 message[3];
    s32 enabled;
    message[0] = status;
    message[1] = first;
    message[2] = second;
    enabled = OSDisableInterrupts();
    SYNMidiInput(synth, message);
    OSRestoreInterrupts(enabled);
}
