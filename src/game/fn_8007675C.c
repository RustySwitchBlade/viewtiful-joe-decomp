#include "game.h"
#include "game_entity.h"

f32 fn_800E93E8(f32, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
int fn_80129E1C(GameEntity *, int, int);
GameEntity *fn_8019D610(u32, s32);

/* Turns towards angle2EC, then runs a state machine on state92. State 0 sets value7EC and goes on to 1. State 1 adds to
   value7EC with time until position.y is at most referenceY + 50 with state7E7 clear, then goes to 2. From 2 up, the
   same test adds one to state92 and scales value7EC down; past 4 it calls fn_800FE8C0. */
void fn_8007675C(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.10471976f);
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }

    switch (e->state92) {
    case 0:
        fn_8019D610(e->value84, 0)->transform.position.y = 0.0f;
        e->state830 = 0;
        e->countA2 = 0;
        e->state7E7 = 1;
        e->value7EC = 16.800001f;
        e->speed7F0 = 0.0f;
        e->flags7E8 = 0x80000100;
        e->value796 = 0;
        e->flags7A8 |= 0x10;
        e->state92++;
        /* fall through */
    case 1:
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        if (e->transform.position.y <= e->referenceY + 50.0f && e->state7E7 == 0) {
            e->state7E7 = 0;
            e->value7EC = 7.0f;
            e->speed7F0 = 0.0f;
            e->flags7E8 = 0x80000100;
            e->flags7A8 &= ~0x10;
            if (e->countA2 == 0) {
                fn_80129E1C(e, 2, 0);
            }
            e->countA2 = 1;
            e->state92++;
        } else if (e->value7EC < 0.0f && e->state2C0 == 0) {
            fn_800FE970(player, e, 0, NULL, 45.0f, 0x2800, 10);
        }
        break;
    case 2:
    case 3:
    case 4:
        if (e->transform.position.y <= e->referenceY + 50.0f && e->state7E7 == 0) {
            if (e->state92 == 2) {
                fn_80129E1C(e, 2, 0);
            }
            e->state92++;
            if (e->state92 > 4) {
                if (e->countA2 == 0) {
                    fn_80129E1C(e, 2, 0);
                }
                e->value7EC = 0.0f;
                fn_800FE8C0(e, 1, 0);
            } else {
                e->value7EC *= 0.4f;
            }
        }
        break;
    }
}
