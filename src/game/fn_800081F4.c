#include "game.h"

typedef struct CardWork {
    s8 state0;
    s8 step;
    u8 pad2;
    u8 value3;
    u8 pad4[0x8];
    s16 valueC;
    u8 padE[0x2];
    s32 value10;
    s32 mountResult[2];
    s32 slotState[2];
    u8 pad24[0x10];
    s32 chan;
    u8 pad38[0x20];
    void *buffer;
    void *workArea;
    void *stat;
} CardWork;

extern CardWork *lbl_80338100;
extern s32 (*lbl_8020E4A0[])(void);

/* Calls the handler of the current state from lbl_8020E4A0. While mountResult of the current channel is -1, only
   state 8 runs; the others return 0. */
s32 fn_800081F4(void)
{
    if (lbl_80338100->mountResult[lbl_80338100->chan] == -1 && lbl_80338100->state0 != 8) {
        return 0;
    }
    return lbl_8020E4A0[lbl_80338100->state0]();
}
