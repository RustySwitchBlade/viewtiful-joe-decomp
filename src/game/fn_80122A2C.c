#include "game.h"

typedef struct Track {
    u16 flags;
    u8 pad2[6];
    u8 mode;
    u8 pad9;
    u16 state;
    u32 stateC;
    u8 pad10[0x327C - 0x10];
} Track;

s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
extern Track lbl_802DE2F4[4];

/* Marks every active track whose mode is in the mask: bit 0 of `state`, or bit 1 of `stateC`. */
void fn_80122A2C(s32 modeMask, s32 useStateC)
{
    s32 i;
    s32 enabled = OSDisableInterrupts();

    for (i = 0; i < 4; i++) {
        if (lbl_802DE2F4[i].flags != 0 && (lbl_802DE2F4[i].mode & modeMask)) {
            if (useStateC == 0) {
                lbl_802DE2F4[i].state |= 1;
            } else {
                lbl_802DE2F4[i].stateC |= 2;
            }
        }
    }
    OSRestoreInterrupts(enabled);
}
