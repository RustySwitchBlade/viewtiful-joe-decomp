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
void fn_80008264(s8 state, s8 step);
void fn_80009384(s32);
s32 fn_80009728(s32);

/* One step of the memory card sequence, for a state that fn_80008264 sets. If chan is 1 and slotState[0] is 1 or 2 it
   goes to state 4; if mountResult of the current channel is -3, to state 0 (channel 0) or 2 (channel 1). Otherwise
   step 0 and step 1 act on the result of fn_80009728, going to the next step or to another state.
   Always returns 0. */
s32 fn_80008820(void)
{
    s32 result;

    if (lbl_80338100->chan == 1 && (lbl_80338100->slotState[0] == 1 || lbl_80338100->slotState[0] == 2)) {
        fn_80008264(4, 0);
        return 0;
    }
    if (lbl_80338100->mountResult[lbl_80338100->chan] == -3) {
        fn_80008264(lbl_80338100->chan == 0 ? 0 : 2, 0);
        return 0;
    }
    switch (lbl_80338100->step) {
    case 0:
        fn_80009384(1);
        result = fn_80009728(3);
        if (result == 0) {
            if (lbl_80338100->chan == 0) {
                fn_80008264(2, 0);
            } else {
                fn_80008264(8, 0);
            }
        } else if (result == 1) {
            if (lbl_80338100->chan == 0) {
                fn_80008264(0, 0);
            } else {
                fn_80008264(2, 0);
            }
        } else if (result == 2) {
            lbl_80338100->value3 = 1;
            lbl_80338100->step++;
        }
        break;
    case 1:
        fn_80009384(8);
        result = fn_80009728(5);
        if (result == 0) {
            fn_80008264(0xD, 0);
        } else if (result == 1) {
            if (lbl_80338100->chan == 0) {
                fn_80008264(2, 0);
            } else {
                fn_80008264(8, 0);
            }
        }
        break;
    }
    return 0;
}
