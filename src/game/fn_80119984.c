#include "game.h"

typedef struct CardMenu {
    u8 pad0[3];
    u8 busy;
    u8 pad4[4];
    s32 op8;
    u8 padC[0x14 - 0xC];
    s32 items[8]; /* CARD results by channel */
    s32 chan;
} CardMenu;

typedef struct CardState {
    s8 state;
    s8 step;
} CardState;

typedef void (*CARDCallback)(s32 chan, s32 result);

extern CardMenu *lbl_80338100;
extern CardState *lbl_8033822C;
extern u32 lbl_8026E958[];

void fn_80009384(s32);
s32 fn_80009728(s32);
void fn_80119B30(void);
void fn_8011A628(s32, s32);
s32 fn_80129D10(s32, s32);
s32 CARDFormatAsync(s32 chan, CARDCallback callback);
s32 CARDGetResultCode(s32 chan);

/* One step of formatting the card in the current channel, after asking twice. Goes to state 5 if the card is gone, to
   state 1 if the answer is no, and to state 2 when the card is formatted. */
void fn_80119984(void)
{
    s32 chan = lbl_80338100->chan;
    s32 result;

    if (lbl_80338100->items[chan] == -3) { /* CARD_RESULT_NOCARD */
        fn_8011A628(5, 0);
        return;
    }
    switch (lbl_8033822C->step) {
    case 0:
        lbl_80338100->busy = 1;
        lbl_8033822C->step++;
        /* fall through */
    case 1:
        fn_80009384(1);
        result = fn_80009728(5);
        if (result == 0) {
            lbl_8033822C->step++;
            lbl_80338100->busy = 1;
        } else if (result == 1) {
            fn_8011A628(1, 0);
        }
        break;
    case 2:
        fn_80009384(8);
        result = fn_80009728(5);
        if (result == 0) {
            CARDFormatAsync(lbl_80338100->chan, 0);
            lbl_8033822C->step++;
        } else if (result == 1) {
            fn_8011A628(1, 0);
        }
        break;
    case 3:
        switch (CARDGetResultCode(chan)) {
        case -1:
            fn_80009384(5);
            break;
        case 0:
            fn_80119B30();
            fn_8011A628(2, 0);
            break;
        default:
            lbl_8033822C->step++;
            break;
        }
        break;
    case 4:
        fn_80009384(0xA);
        if (lbl_8026E958[0] & 0x100) {
            fn_80129D10(1, 6);
            fn_80119B30();
            if (lbl_80338100->op8 != 1) {
                fn_8011A628(0xB, 0);
            }
        }
        break;
    }
}
