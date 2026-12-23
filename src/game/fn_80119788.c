#include "game.h"

typedef struct CardMenu {
    u8 pad0[0x14];
    s32 items[8]; /* CARD results by channel */
    s32 chan;
} CardMenu;

extern CardMenu *lbl_80338100;
extern u32 lbl_8026E958[];
void fn_80009384(s32);
void fn_80119B30(void);
void fn_8011A628(s32, s32);
s32 fn_80129D10(s32, s32);

/* One step of the state for a missing card: resets the menu state when the current channel's result is no longer -3,
   else goes to state 1 on input 0x100. */
void fn_80119788(void)
{
    if (lbl_80338100->items[lbl_80338100->chan] != -3) { /* CARD_RESULT_NOCARD */
        fn_80119B30();
        return;
    }
    fn_80009384(0);
    if (lbl_8026E958[0] & 0x100) {
        fn_80129D10(1, 6);
        fn_8011A628(1, 0);
    }
}
