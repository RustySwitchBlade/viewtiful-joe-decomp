#include "game.h"
#include "game_entity.h"

/* The object an entity's hit list points to. */
typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
    u8 pad3C[0x5C - 0x3C];
    u32 flags5C;
} HitSource;

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource *sourceC0;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} HitInfo;

void fn_80061C60(GameEntity *);
void fn_80067FD8(GameEntity *, s32);
void fn_800A270C(GameEntity *, s32);
int fn_800A3F1C(GameEntity *, f32, int);
u8 fn_800A3F44(GameEntity *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Does nothing when kind90 is 3 or the hit block has no hit. Otherwise it passes an amount that depends on the hit
   source's flags to fn_800A270C, unless state830 is 0xFF, and calls fn_800FE8C0(e, 3, 0) if valueFAC is 0 or less.
   Bit 0x10000 of flagsA14 is cleared, then set if state830 is not 0xFF and the source has flag 0x10000 (flags5C)
   or 0x10000000 (flags38). */
void fn_80065E50(GameEntity *e)
{
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    HitSource *source = hit->sourceC0;

    if (e->kind90 == 3 || hit->count102 == 0) {
        return;
    }
    e->flagsA14 &= ~0x10000;
    if (e->state830 != 0xFF) {
        if (source->flags5C & 0x10000) {
            if (source->flags38 & 0x08000000) {
                e->flagsA14 |= 0x10000;
                if (e->state94 == 0x97) {
                    fn_80061C60(e);
                }
                fn_800A270C(e, 0x4B);
                fn_800A3F44(e, 0xF);
            } else {
                e->flagsA14 |= 0x10000;
                if (e->state94 == 0x97) {
                    fn_80061C60(e);
                }
                fn_800A270C(e, 0x12C);
                fn_800A3F44(e, 0xF);
            }
        } else if (source->flags38 & 0x10000000) {
            e->flagsA14 |= 0x10000;
            if (e->state94 == 0x97) {
                fn_80061C60(e);
            }
            fn_800A270C(e, 0x19);
        } else {
            fn_800A270C(e, 0xA);
            if (source->flags5C & 2) {
                if (fn_800A3F1C(e, 30.0f, 5) != 0) {
                    fn_800A3F44(e, 0xF);
                    fn_80067FD8(e, 3);
                }
            } else {
                if (fn_800A3F1C(e, 30.0f, 0x14) != 0) {
                    fn_800A3F44(e, 0xF);
                    fn_80067FD8(e, 3);
                }
            }
        }
    }
    if (e->valueFAC <= 0) {
        fn_800FE8C0(e, 3, 0);
    }
}
