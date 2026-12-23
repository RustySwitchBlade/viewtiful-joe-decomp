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
extern s32 lbl_8026E958[];
void fn_80008264(s8 state, s8 step);
void fn_80009384(s32);
s32 fn_80129D10(s32, s32);

/* The handler of card state 9. With chan 0 it clears slotState[0] and goes to state 2. With chan 1 it goes to state 4
   if slotState[0] is 1 or 2, or to state 2 if the mount result is not -3; otherwise it creates sprite 0 (fn_80009384)
   and goes to state 8 on bit 0x100 of lbl_8026E958. Always returns 0. */
s32 fn_80008B30(void)
{
    if (lbl_80338100->chan == 1) {
        if ((u32)(lbl_80338100->slotState[0] - 1) <= 1) {
            fn_80008264(4, 0);
            return 0;
        }
    } else if (lbl_80338100->chan == 0) {
        lbl_80338100->slotState[0] = 0;
        fn_80008264(2, 0);
        return 0;
    }
    if (lbl_80338100->mountResult[lbl_80338100->chan] != -3) {
        fn_80008264(lbl_80338100->chan == 0 ? 0 : 2, 0);
        return 0;
    }
    if (lbl_80338100->slotState[0] == -2) {
        lbl_80338100->chan = 0;
        fn_80009384(0);
        lbl_80338100->chan = 1;
    } else {
        fn_80009384(0);
    }
    if (lbl_8026E958[0] & 0x100) {
        fn_80129D10(1, 6);
        if (lbl_80338100->chan == 0) {
            fn_80008264(2, 0);
        } else {
            fn_80008264(8, 0);
        }
    }
    return 0;
}
