#include "game.h"
#include "game_entity.h"

f32 fn_80032CF8(GameEntity *);
s32 fn_80005378(s32, s32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
int fn_80129E1C(GameEntity *, int, int);
GameEntity *fn_800C503C(s16, s8, s32, s32);
void fn_800EA618(void *a, void *b, int c);
GameEntity *fn_8019D610(u32, s32);

/* Moves the entity by its speed; each time it is down at its reference height with state7E7 clear the speeds
   are reduced, and the fifth time fn_800FE8C0 is called instead */
void fn_800A6CB8(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;
    GameVec3 offset;

    switch (entity->state92) {
    case 0:
        fn_8019D610(entity->value84, 0)->transform.position.y = 0.0f;
        entity->state830 = 0;
        entity->countA2 = 0;
        entity->flags7A8 |= 0x10;
        entity->state7E7 = 2;
        entity->value7EC = 28.0f;
        entity->flags7E8 = 0x80000100;
        entity->speed7F0 = fn_80032CF8(entity) >= 0.0f ? -11.2f : 11.2f;
        entity->value7B4 = entity->speed7F0;
        entity->flags7E8 = 0x80000100;
        entity->state92++;
    case 1:
        fn_800FE808(entity, entity->speed7F0 * frame, entity->transform.rotation.y);
        if (entity->transform.position.y <= entity->referenceY + entity->countA2 && entity->state7E7 == 0) {
            fn_80005378(2, 12, 15.0f);
            entity->state7E7 = 0;
            entity->flags7E8 = 0x80000100;
            entity->value7EC = 9.8f;
            entity->value7B4 *= 0.5f;
            if (entity->countA2 == 0) {
                fn_80129E1C(entity, 2, 0);
            }
            entity->countA2 = 1;
            entity->state92++;
        }
        if (entity->state2C0 == 0) {
            offset.x = 0.0f;
            offset.y = 45.0f;
            offset.z = 0.0f;
            if (entity->speed7F0 < 0.0f) {
                offset.z -= 35.0f;
            } else if (entity->speed7F0 > 0.0f) {
                offset.z += 35.0f;
            }
            fn_800FE970(player, entity, 0, &offset, 45.0f, 0x2800, 10);
        }
        break;
    case 2:
    case 3:
    case 4:
        fn_800FE808(entity, entity->value7B4 * frame, entity->transform.rotation.y);
    case 5:
        if (entity->transform.position.y <= entity->referenceY + entity->countA2 && entity->state7E7 == 0) {
            if (entity->state92 == 2) {
                fn_80129E1C(entity, 2, 0);
            }
            entity->state92++;
            if (entity->state92 > 5) {
                if (entity->countA2 == 0) {
                    fn_80129E1C(entity, 2, 0);
                }
                fn_800FE8C0(entity, 1, 2);
            } else {
                entity->value7EC *= 0.4f;
                entity->value7B4 *= 0.6f;
            }
        }
        break;
    }
}

/* State machine on state92. State 0 sets angle2EC and speed7F0 by the sign of fn_80032CF8 and goes on to 1, which calls
   fn_800FE808 with that speed until position.y is at most referenceY + countA2 with state7E7 clear, then goes to 3.
   From 3 up, the same test adds one to state92 and scales value7EC and value7B4 down; past 6 it calls fn_800FE8C0. */
void fn_800A7008(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        e->angle2EC = fn_80032CF8(e) >= 0.0f ? 3.1415927f : 0.0f;
        fn_8019D610(e->value84, 0)->transform.position.y = 0.0f;
        e->transform.rotation.y = 0.0f;
        e->state830 = 0;
        e->countA2 = 0;
        e->flags7A8 |= 0x10;
        e->state7E7 = 2;
        e->flags7E8 = 0x80000100;
        e->value7EC = 7.0f;
        e->speed7F0 = fn_80032CF8(e) >= 0.0f ? -18.48f : 18.48f;
        e->state92++;
        /* fall through */
    case 1:
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        e->value7EC += step * 0.7f;
        if (e->transform.position.y <= e->referenceY + e->countA2 && e->state7E7 == 0) {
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
    case 3:
    case 4:
    case 5:
        fn_800FE808(e, e->value7B4 * step, e->angle2EC);
        /* fall through */
    case 6:
        if (e->transform.position.y <= e->referenceY + e->countA2 && e->state7E7 == 0) {
            if (e->state92 == 3) {
                fn_80129E1C(e, 2, 0);
            }
            e->state92++;
            if (e->state92 > 6) {
                if (e->countA2 == 0) {
                    fn_80129E1C(e, 2, 0);
                }
                fn_800FE8C0(e, 1, 2);
            } else {
                e->value7EC *= 0.3f;
                e->value7B4 *= 0.4f;
            }
        }
        break;
    }
}

/* State machine on state92. State 0 sets value7EC and goes on to 1, which adds to value7EC until position.y is at most
   referenceY + countA2 with state7E7 clear. In states 2 to 4 the same test adds one to state92 and scales value7EC
   down; past 4 it calls fn_800FE8C0. */
void fn_800A7384(GameEntity *e)
{
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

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
        if (e->transform.position.y <= e->referenceY + e->countA2 && e->state7E7 == 0) {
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
            fn_800FE970(player, e, 0, 0, 45.0f, 0x2800, 10);
        }
        break;
    case 2:
    case 3:
    case 4:
        if (e->transform.position.y <= e->referenceY + e->countA2 && e->state7E7 == 0) {
            if (e->state92 == 2) {
                fn_80129E1C(e, 2, 0);
            }
            e->state92++;
            if (e->state92 > 4) {
                if (e->countA2 == 0) {
                    fn_80129E1C(e, 2, 0);
                }
                e->value7EC = 0.0f;
                fn_800FE8C0(e, 1, 2);
            } else {
                e->value7EC *= 0.4f;
            }
        }
        break;
    }
}

void fn_800A764C(GameEntity *e) {
    GameEntity *object;
    if (*(GameEntity **)((u8 *)e + 0xFE0) != 0) {
        return;
    }
    fn_80129E1C(e, 1, 0);
    object = fn_800C503C(0x2C7, 0, *(s32 *)((u8 *)e + 0x84), 0);
    if (object != 0) {
        *(u32 *)((u8 *)object + 0x10C) = 0x01040100;
        *(f32 *)((u8 *)object + 0xB4) = 1.0f;
        *(f32 *)((u8 *)object + 0xC4) = 1.1f;
        *(f32 *)((u8 *)object + 0x98) = 6.0f;
        *(f32 *)((u8 *)object + 0x238) = 40.0f;
        *(f32 *)((u8 *)object + 0x44) += 45.0f;
        *(GameEntity **)((u8 *)e + 0xFE0) = object;
        fn_800EA618((u8 *)object + 0x258, e, 0);
        *(s16 *)((u8 *)object + 0xD4) = -1;
    }
}
