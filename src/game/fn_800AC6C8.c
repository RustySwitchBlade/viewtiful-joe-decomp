#include "game.h"
#include "game_entity.h"

typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
} HitSource;

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource *sourceC0;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} HitInfo;

void fn_800FE8C0(GameEntity *, s32, s32);

/* When the hit block has a count and kind90 is not 3, sets valueFAC to 1000. If bit 0x40000000 of flagsAA4 and
   value52453 are also set, goes to state 2 with the second state byte picked from the hit source's flags. */
void fn_800AC6C8(GameEntity *e)
{
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    HitSource *source;

    if (e->kind90 != 3 && hit->count102 != 0) {
        e->valueFAC = 1000;
        source = hit->sourceC0;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
            if (source->flags38 & 0x100000) {
                fn_800FE8C0(e, 2, 3);
            } else if (source->flags38 & 0x40) {
                fn_800FE8C0(e, 2, 6);
            } else if (source->flags38 & 0x10) {
                fn_800FE8C0(e, 2, 5);
            } else {
                fn_800FE8C0(e, 2, 4);
            }
        }
    }
}
