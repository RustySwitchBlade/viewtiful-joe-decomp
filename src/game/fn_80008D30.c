#include "game.h"

typedef struct CardWork {
    s8 state0;
    s8 step;
    u8 pad2[0x12];
    s32 mountResult[2];
    s32 slotState[2];
    u8 pad24[0x10];
    s32 chan;
} CardWork;

extern CardWork *lbl_80338100;
extern const char lbl_801F6E38[];
void fn_80008264(s8 state, s8 step);
s32 fn_800092BC(s32, s32);
void fn_800090C0(s32 chan, s32 result);
s32 CARDDeleteAsync(s32 chan, const char *fileName, void *callback);
s32 CARDFormatAsync(s32 chan, void *callback);
s32 CARDGetResultCode(s32 chan);

/* Step 0 deletes the save file (state 12) or formats the card; step 1 waits for the result, and a failure goes to
   fn_800090C0. Always returns 0. */
s32 fn_80008D30(void)
{
    s32 result;

    fn_800092BC(lbl_80338100->chan, 0);
    switch (lbl_80338100->step) {
    case 0:
        if (lbl_80338100->state0 == 12) {
            CARDDeleteAsync(lbl_80338100->chan, lbl_801F6E38, 0);
        } else {
            CARDFormatAsync(lbl_80338100->chan, 0);
        }
        lbl_80338100->step++;
        break;
    case 1:
        result = CARDGetResultCode(lbl_80338100->chan);
        if (result == 0) {
            lbl_80338100->slotState[lbl_80338100->chan] = 0;
            fn_80008264(lbl_80338100->chan == 0 ? 0 : 2, 0);
        } else {
            fn_800090C0(lbl_80338100->chan, result);
        }
        break;
    }
    return 0;
}
