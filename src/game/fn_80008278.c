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
extern u8 lbl_80257CA0[];
extern u8 lbl_80261CA0[];
extern u8 lbl_802C8C00[];

void fn_80008264(s8 state, s8 step);
s32 fn_800092BC(s32 chan, s32 arg);

/* Counts step up to 0x3C, calling fn_800092BC each time, and sets the buffers and start values of the card work.
   Returns 1 if bit 0x2000 of lbl_803381B4 is set; otherwise it goes to state 1 and returns 0. */
s32 fn_80008278(void)
{
    u32 *flags;

    if (lbl_80338100->step < 0x3C) {
        lbl_80338100->step++;
        fn_800092BC(lbl_80338100->chan, 0);
    }
    lbl_80338100->buffer = lbl_802C8C00;
    lbl_80338100->workArea = lbl_80257CA0;
    lbl_80338100->stat = lbl_80261CA0;
    lbl_80338100->valueC = 0;
    lbl_80338100->chan = 0;
    lbl_80338100->value10 = 0;
    lbl_80338100->value3 = 0;
    flags = &lbl_803381B4;
    if (*flags & 0x2000) {
        return 1;
    }
    fn_80008264(1, 0);
    return 0;
}
