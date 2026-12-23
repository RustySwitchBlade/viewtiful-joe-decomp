#include "game.h"
#include "game_entity.h"

/* A field the shared struct doesn't name yet */
#define HANDLE81C(e) (*(int *)((u8 *)(e) + 0x81C))
#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef void (*EntityHandler)(GameEntity *);

int fn_80129E1C(GameEntity *, int, int);
void fn_800DD9A0(GameEntity *, const void *);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_801208B0(int handle);
void fn_8019C5C0(GameEntity *);
void fn_800DD4C4(GameEntity *);
void fn_800A270C(void *, s32);

extern u8 lbl_802189C0[];
extern u8 lbl_80218A68[];
extern EntityHandler lbl_80218AD8[];

/* Per-frame update: value7EC falls by 1.8 a unit of time, down to -20, and moves the entity along y. At 105 above
   referenceY it stops there and value7EC turns to a third upwards. Then the handler for kind90 runs, and countA0 and
   countA2 count down; while kind90 is at most 1, each is set back to 0 with an action when it drops below zero. */
void fn_80069E1C(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 offset = { 0.0f, 0.0f, 0.0f };

    e->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->transform.position.y > e->limit2E0) {
        e->transform.position.y = e->limit2E0;
    }
    e->value7EC -= dt * 1.8f;
    if (e->value7EC < -20.0f) {
        e->value7EC = -20.0f;
    }
    e->transform.position.y += e->value7EC * dt;
    if (e->transform.position.y <= e->referenceY + 105.0f) {
        e->transform.position.y = e->value260 = e->referenceY + 105.0f;
        if ((s32)e->flags7E8 < 0) {
            fn_80129E1C(e, 2, 0);
        } else if (HANDLE81C(e) == 0) {
            HANDLE81C(e) = fn_80129E1C(e, 0, 0);
        }
        e->flags7E8 = 0;
        e->state7E7 = 0;
        e->value7EC /= -3.0f;
    } else {
        e->flags7E8 = 0x80000000;
    }
    lbl_80218AD8[e->kind90](e);
    if (e->flags7A8 & 1) {
        e->transform.position.x = 0.0f;
    }
    e->countA0--;
    if (e->kind90 <= 1 && e->countA0 < 0) {
        e->countA0 = 0;
        fn_800DD9A0(e, lbl_802189C0);
    }
    e->countA2--;
    if (e->kind90 <= 1 && e->countA2 < 0) {
        e->countA2 = 0;
        if (e->offset268.z > 0.0f) {
            fn_800DD9A0(e, lbl_80218A68);
        }
        fn_800FE970(player, e, 0, &offset, 90.0f, 0x4000, 10);
    }
    if (e->transform.position.z <= 600.0f) {
        fn_800FE8C0(e, 3, 0);
    }
    if ((s32)e->flags7A8 < 0) {
        if (HANDLE81C(e) != 0) {
            fn_801208B0(HANDLE81C(e));
            HANDLE81C(e) = 0;
        }
        fn_8019C5C0(e);
    } else {
        fn_800DD4C4(e);
    }
}

void fn_8006A0BC(u8 *entity)
{
    u8 *part = entity + 0x5E8;
    if (AT(s16, part, 0x102) != 0) {
        u8 *info;
        Game *game;
        fn_800A270C(entity, 0x64);
        info = AT(u8 *, part, 0xC0);
        game = lbl_803381B0;
        AT(GameVec3, entity, 0x7AC) = AT(GameVec3, AT(u8 *, info, 0x28), 0x60);
        if (AT(u32, game, 0xAA4) & 0x40000000) {
            AT(s16, entity, 0xA0) = 0x1E;
            if (AT(u32, info, 0x38) & 0x40) {
                AT(f32, entity, 0x7EC) = (AT(u8, game, 0x52453) + 1) * 3 + 15;
            } else {
                AT(f32, entity, 0x7EC) = 10.0f;
            }
        }
    }
    AT(f32, entity, 0x218) = 0.10000000149011612f;
}
