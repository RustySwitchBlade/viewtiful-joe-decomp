#include "game.h"
#include "game_entity.h"

f32 fn_800E93E8(f32, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
int fn_80129E1C(GameEntity *, int, int);
GameEntity *fn_8019D610(u32, s32);

/* Turns towards angle2EC, then runs a state machine on state92. State 0 calls fn_800FE8C0 while countA0 is zero;
   otherwise it goes on to state 1 when position.y is at most referenceY + 50 with state7E7 clear, and until then calls
   fn_800FE970 while value7EC is negative, state2C0 is 0 and either state95 is not 1 or countA2 is not 0. States 1 to 3
   add one to state92 under the same height test and scale value7EC by 0.4; past 3 it calls fn_800FE8C0 instead. */
void fn_80075CB8(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;

    e->transform.rotation.y +=
        fn_800E93E8(e->transform.rotation.y, e->angle2EC, lbl_803381B0->value52484 * 0.10471976f);
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }

    switch (e->state92) {
    case 0:
        if (e->countA0 == 0) {
            fn_800FE8C0(e, 1, 0);
            break;
        }
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        if (e->transform.position.y <= e->referenceY + 50.0f && e->state7E7 == 0) {
            fn_8019D610(e->value84, 0)->transform.position.y = 0.0f;
            e->state7E7 = 0;
            e->value7EC = 8.400001f;
            e->speed7F0 = 0.0f;
            e->flags7E8 = 0x80000100;
            e->flags7A8 &= ~0x10;
            if (e->countA2 == 0) {
                fn_80129E1C(e, 2, 0);
            }
            e->countA2 = 1;
            e->state92++;
        } else if (e->value7EC < 0.0f && e->state2C0 == 0 && (e->state95 != 1 || e->countA2 != 0)) {
            GameVec3 offset;

            offset.x = 0.0f;
            offset.y = -35.0f;
            offset.z = 0.0f;
            fn_800FE970(player, e, 0, &offset, 45.0f, 0x2800, 10);
        }
        break;
    case 1:
    case 2:
    case 3:
        if (e->transform.position.y <= e->referenceY + 50.0f && e->state7E7 == 0) {
            if (e->state92 == 1) {
                fn_80129E1C(e, 2, 0);
            }
            e->state92++;
            if (e->state92 > 3) {
                e->value7EC = 0.0f;
                fn_800FE8C0(e, 1, 0);
            } else {
                e->value7EC *= 0.4f;
            }
        }
        break;
    }
}
