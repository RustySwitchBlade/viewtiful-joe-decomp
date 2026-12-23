#include "game.h"
#include "game_entity.h"

f32 fn_800E93E8(f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
int fn_80129E1C(GameEntity *, int, int);
GameEntity *fn_8019D610(u32, s32);

/* Turns towards angle2EC, then runs a state machine on state92. State 0 sets speed7F0 by which side of the entity the
   player is on and goes on to 1. States 1 to 4 call fn_800FE808 with a speed. In states 1 to 5, position.y at most
   referenceY + 50 with state7E7 clear adds one to state92; past 5 it calls fn_800FE8C0. */
void fn_80075F80(GameEntity *e)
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
        e->value7EC = 28.0f;
        e->state830 = 0;
        e->countA2 = 0;
        e->flags7A8 |= 0x10;
        e->state7E7 = 2;
        e->flags7E8 = 0x80000100;
        if (player->transform.position.z > e->transform.position.z) {
            e->speed7F0 = -11.2f;
        } else {
            e->speed7F0 = 11.2f;
        }
        e->value7B4 = e->speed7F0;
        e->flags7E8 = 0x80000100;
        e->state92++;
        /* fall through */
    case 1:
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->transform.position.y <= e->referenceY + 50.0f && e->state7E7 == 0) {
            fn_80005378(2, 12, 15.0f);
            e->state7E7 = 0;
            e->flags7E8 = 0x80000100;
            e->value7EC = 9.8f;
            e->value7B4 *= 0.5f;
            if (e->countA2 == 0) {
                fn_80129E1C(e, 2, 0);
            }
            e->countA2 = 1;
            e->state92++;
        }
        if (e->state2C0 == 0) {
            GameVec3 offset;

            offset.x = 0.0f;
            offset.y = 45.0f;
            offset.z = 0.0f;
            if (e->speed7F0 < 0.0f) {
                offset.z -= 35.0f;
            } else if (e->speed7F0 > 0.0f) {
                offset.z += 35.0f;
            }
            fn_800FE970(player, e, 0, &offset, 45.0f, 0x2800, 10);
        }
        break;
    case 2:
    case 3:
    case 4:
        fn_800FE808(e, e->value7B4 * step, e->transform.rotation.y);
        /* fall through */
    case 5:
        if (e->transform.position.y <= e->referenceY + 50.0f && e->state7E7 == 0) {
            if (e->state92 == 2) {
                fn_80129E1C(e, 2, 0);
            }
            e->state92++;
            if (e->state92 > 5) {
                if (e->countA2 == 0) {
                    fn_80129E1C(e, 2, 0);
                }
                fn_800FE8C0(e, 1, 0);
            } else {
                e->value7EC *= 0.4f;
                e->value7B4 *= 0.6f;
            }
        }
        break;
    }
}
