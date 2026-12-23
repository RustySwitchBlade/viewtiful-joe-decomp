#include "game.h"

/* volatile, as in fn_800E0C1C: with plain declarations the code does not match. */
extern volatile u8 lbl_803381AC;
extern volatile s32 lbl_803381A0;
extern u32 lbl_802D95D0[];

/* Resets the load state used by fn_800E0E7C and the two load addresses in the work area: unk580 in main memory and
   unk584 in ARAM. */
void fn_800E0E2C(void)
{
    Game *game = lbl_803381B0;

    lbl_803381AC = 0;
    lbl_803381A0 = -1;
    game->unk580 = (void *)0x808D0000;
    game->unk584 = lbl_802D95D0[0];
    game->unk588 = 0;
    game->unk58C = 0;
    game->unk59C = 0;
    game->unk5A0 = 0;
    game->unk594 = 0;
    game->unk598 = 0;
    game->unkA48 = 0;
    game->unkA4C = 0;
}
