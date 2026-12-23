#include "game.h"

void fn_80156B14(GameEntity *);
extern void (*lbl_80241D18[])(GameEntity *);

/* Runs the five handlers of lbl_80241D18 while bit 0x4000 of the game's word at 0x120 is set, then fn_80156B14. */
void fn_80156808(GameEntity *entity)
{
    s16 i;
    s16 count = 5;

    if (*(u32 *)((u8 *)lbl_803381B0 + 0x120) & 0x4000) {
        for (i = 0; i < count; i++) {
            lbl_80241D18[i](entity);
        }
    }
    fn_80156B14(entity);
}
