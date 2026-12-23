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

/* One step of a card sequence state. Goes to another state when the card's mount result is -3 or, for card 1, when
   slotState[0] is 1 or 2; otherwise creates sprite 4 (state 10) or 3 (fn_80009384) and leaves on button 0x100. Always returns 0. */
s32 fn_80008C38(void)
{
    if (lbl_80338100->chan == 1 && (u32)(lbl_80338100->slotState[0] - 1) <= 1) {
        fn_80008264(4, 0);
        return 0;
    }
    if (lbl_80338100->mountResult[lbl_80338100->chan] == -3) {
        fn_80008264(lbl_80338100->chan == 0 ? 0 : 2, 0);
        return 0;
    }
    if (lbl_80338100->state0 == 10) {
        fn_80009384(4);
    } else {
        fn_80009384(3);
    }
    if (lbl_8026E958[0] & 0x100) {
        if (lbl_80338100->chan == 0) {
            fn_80008264(2, 0);
        } else if (lbl_80338100->slotState[0] == 0 || lbl_80338100->slotState[0] == -2 ||
                   lbl_80338100->slotState[0] == -1) {
            fn_80008264(8, 0);
        } else {
            fn_80008264(4, 0);
        }
    }
    return 0;
}
