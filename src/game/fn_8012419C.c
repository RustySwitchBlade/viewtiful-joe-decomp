#include "game.h"

typedef struct Voice {
    u16 active;
    u8 pad2[6];
    u8 group;
    u8 pad9[2];
    u8 state;
    u8 padC[0x20 - 0xC];
    u32 flags;
    u8 pad24[0x14C - 0x24];
} Voice;

extern Voice lbl_802EACE4[4];
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);

void fn_8012419C(s32 group, u32 mode)
{
    s32 level = OSDisableInterrupts();
    s32 i;
    for (i = 0; i < 4; i++) {
        Voice *voice = &lbl_802EACE4[i];
        if (voice->active != 0 && (voice->group & group)) {
            switch (mode) {
            case 1:
                voice->state |= 2;
                break;
            case 0:
                voice->state |= 1;
                break;
            case 2:
                voice->flags |= 8;
                break;
            }
        }
    }
    OSRestoreInterrupts(level);
}
