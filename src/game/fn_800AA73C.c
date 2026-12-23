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

/* The four bytes at 0xFA8, which this file copies to kind90..state93. */
typedef struct EntityFA8 {
    u8 pad0[0xFA8];
    u8 kindFA8;
    u8 stateFA9;
    u8 stateFAA;
    u8 stateFAB;
} EntityFA8;

#define SAVED(e) ((EntityFA8 *)(e))

void fn_800A270C(GameEntity *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);

#define RESTORE_STATE(e)                     \
    (e)->kind90 = SAVED(e)->kindFA8;         \
    (e)->state91 = SAVED(e)->stateFA9;       \
    (e)->state92 = SAVED(e)->stateFAA;       \
    (e)->state93 = SAVED(e)->stateFAB;

/* When the hit block has a count: calls fn_800A270C with 50 to 80, then sets state 3 when valueFAC is not positive,
   the saved bytes when it is at least 750 or their first is 2, and else state 1, 2. */
void fn_800AA73C(GameEntity *e)
{
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    s32 amount;

    if (e->state830 != 0xFF && hit->count102 != 0) {
        amount = 60;
        if (e->state95 <= 1) {
            amount = 80;
        }
        if (hit->sourceC0->flags38 & 0x200) {
            amount -= 10;
        }
        fn_800A270C(e, amount);
        e->state830 = 0;
        if (e->valueFAC <= 0) {
            fn_800FE8C0(e, 3, 0);
        } else if (e->state95 <= 1) {
            if (e->valueFAC < 750) {
                if (SAVED(e)->kindFA8 == 2) {
                    RESTORE_STATE(e);
                } else {
                    fn_800FE8C0(e, 1, 2);
                }
            } else {
                RESTORE_STATE(e);
            }
        } else {
            if (e->valueFAC < 750) {
                if (SAVED(e)->kindFA8 == 2) {
                    RESTORE_STATE(e);
                } else {
                    fn_800FE8C0(e, 1, 2);
                }
            } else {
                RESTORE_STATE(e);
            }
        }
    }
}
