#include "game.h"

/* One area's entry in a stage's table: a list of functions. */
typedef struct {
    s16 count;
    void (**functions)(s8);
} AreaEntry;

typedef struct {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0xC8C - 0xA74];
    s8 stageC8C;
    s8 areaC8D;
    u8 padC8E[0xC94 - 0xC8E];
    u8 countC94;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)

extern AreaEntry *lbl_80223090[];

/* Calls the functions listed for the current stage and area with their index, skipping empty entries. Stores their
   number in countC94, and sets bit 0x00100000 of flagsA70 if at least one was called. */
void fn_800D7E1C(void)
{
    AreaEntry *entries = lbl_80223090[GAME->stageC8C];
    s16 i;

    GAME->countC94 = entries[GAME->areaC8D].count;
    GAME->flagsA70 &= ~0x00100000;
    if (entries[GAME->areaC8D].count != 0) {
        for (i = 0; i < entries[GAME->areaC8D].count; i++) {
            if (entries[GAME->areaC8D].functions != NULL) {
                entries[GAME->areaC8D].functions[i](i);
                GAME->flagsA70 |= 0x00100000;
            }
        }
    }
}
