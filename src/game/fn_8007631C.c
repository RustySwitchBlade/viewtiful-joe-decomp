#include "game.h"
#include "game_entity.h"

s32 fn_80005378(s32, s32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
int fn_80129E1C(GameEntity *, int, int);
GameEntity *fn_8019D610(u32, s32);

/* State machine on state92. State 0 sets speed7F0 by which side of the entity the player is on and goes on to 1 or 2.
   These call fn_800FE808 with that speed until position.y is at most referenceY + 50 with state7E7 clear, then go to 3.
   From 3 up, the same test adds one to state92 and scales value7EC and value7B4 down; past 6 it calls fn_800FE8C0. */
void fn_8007631C(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_8019D610(e->value84, 0)->transform.position.y = 0.0f;
        e->transform.rotation.y = 0.0f;
        e->value7EC = 7.0f;
        e->state830 = 0;
        e->countA2 = 0;
        e->flags7E8 = 0x80000100;
        e->flags7A8 |= 0x10;
        e->state7E7 = 2;
        if (player->transform.position.z > e->transform.position.z) {
            e->state92 = 2;
            e->speed7F0 = -18.48f;
        } else {
            e->state92 = 1;
            e->speed7F0 = 18.48f;
        }
        if (player->transform.position.z > e->transform.position.z) {
            goto state2;
        }
        /* fall through */
    case 1:
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        e->value7EC += step * 0.7f;
        if (e->transform.position.y <= e->referenceY + 50.0f && e->state7E7 == 0) {
            fn_80005378(2, 12, 15.0f);
            e->state7E7 = 0;
            e->flags7E8 = 0x80000100;
            e->value7EC = 9.8f;
            e->value7B4 = 4.48f;
            if (e->countA2 == 0) {
                fn_80129E1C(e, 2, 0);
            }
            e->countA2 = 1;
            e->state92 = 3;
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
    state2:
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        e->value7EC += step * 0.7f;
        if (e->transform.position.y <= e->referenceY + 50.0f && e->state7E7 == 0) {
            fn_80005378(2, 12, 15.0f);
            e->state7E7 = 0;
            e->flags7E8 = 0x80000100;
            e->value7EC = 9.8f;
            e->value7B4 = -4.48f;
            if (e->countA2 == 0) {
                fn_80129E1C(e, 2, 0);
            }
            e->countA2 = 1;
            e->state92 = 3;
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
    case 3:
    case 4:
    case 5:
        fn_800FE808(e, e->value7B4 * step, e->transform.rotation.y);
        /* fall through */
    case 6:
        if (e->transform.position.y <= e->referenceY + 50.0f && e->state7E7 == 0) {
            if (e->state92 == 3) {
                fn_80129E1C(e, 2, 0);
            }
            e->state92++;
            if (e->state92 > 6) {
                if (e->countA2 == 0) {
                    fn_80129E1C(e, 2, 0);
                }
                fn_800FE8C0(e, 1, 0);
            } else {
                e->value7EC *= 0.3f;
                e->value7B4 *= 0.4f;
            }
        }
        break;
    }
}
