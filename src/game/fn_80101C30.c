#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[2];
    u8 state92;
    u8 pad93;
    u8 value94;
    u8 pad95[0x2EC - 0x95];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0xB30 - 0x797];
    union {
        u32 word;
        u8 bytes[4];
    } valueB30;
    u8 padB34[0x10FC - 0xB34];
    u16 value10FC;
    u16 value10FE;
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0x52484];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;

int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(void *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800F9D48(void *);

/*
 * Turns transform.rotation.y toward angle2EC and wraps it to -pi..pi. State 0 picks an animation from value94 and
 * the high half of valueB30, then sets state 1; every call advances the animation with fn_800E36CC.
 */
void fn_80101C30(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;

    e->flags8C |= 0x800;
    e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.41887903f);
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }
    if (e->state92 == 0) {
        if (e->value94 == 6) {
            if ((e->valueB30.word & 0xFFFF0000) == 0x01090000
                || (e->valueB30.word & 0xFFFF0000) == 0x01070000
                || (e->valueB30.word & 0xFFFF0000) == 0x010A0000) {
                fn_800E348C(e, 0x49, 0x24, 0, 5);
            } else {
                fn_800E348C(e, 0x49, 0, 4, 2);
            }
            e->valueB30.bytes[0] = 0;
            e->valueB30.bytes[1] = 0;
            e->valueB30.bytes[2] = 0;
            e->valueB30.bytes[3] = 0;
        } else {
            fn_800E348C(e, 1, 0, 1, 4);
        }
        e->value10FC = 0;
        e->value10FE = 0;
        fn_800F9D48(e);
        e->value796 = 0;
        e->state92 = 1;
    }
    fn_800E36CC(e);
}
