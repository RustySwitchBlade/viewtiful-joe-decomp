#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0

/* A damage record (fn_800DD9A0). */
typedef struct {
    s32 id;
    GameVec3 position;
    u32 words10[3];
    f32 radius;
    u32 words20[2];
    u32 flags;
    u16 value2C;
    u8 value2E;
    u8 value2F;
    u8 power;
    u8 pad31[3];
    u32 value34;
} DamageRecord;

extern GameEntity lbl_802C6280;

f32 fn_80033188(const GameVec3 *a, const GameVec3 *b);
void fn_800A1198(GameEntity *);
s32 fn_800A1DF8(GameEntity *, GameWorldObject *, s32);
GameWorldObject *fn_800A1FE0(GameEntity *, s32);
GameWorldObject *fn_800C503C(s32, s32, u32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800DD9A0(GameEntity *, const void *);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800FE8C0(GameEntity *, int, int);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
s32 fn_80129D10(s32, s32);
void fn_8019BF80(s32);

void fn_800574E8(GameEntity *);

/* State 0 sets rotation.y to 0 or pi depending on which side of target820 the entity is (by z, or by the result of
   fn_80033188 when bit 0x40000000 of the game's word at 0xA8C is set), sets up the fields state 1 uses and goes on to
   it. State 1 calls fn_800FE8C0 after 360 time units, when state2C0 or bit 0x20 of flags174 is set, when position.y
   reaches referenceY + 1500 or limit2E0, or when it is down to referenceY + 40 while state7E7 is 0; otherwise it calls
   fn_800FE970. Every call raises value7EC. */
void fn_80057294(GameEntity *e) {
    f32 dt = GAME->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 offset;

    switch (e->state92) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_800574E8(e);
        }
        fn_800E348C(e, 2, 0, 5, 3);
        e->state830 = 0;
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        if (!(GAME->flagsA8C & 0x40000000)) {
            e->transform.rotation.y = e->target820.z > e->transform.position.z ? 0.0f : GAME_PI;
        } else {
            e->transform.rotation.y = fn_80033188(&e->target820, &e->transform.position) < 0.0f ? 0.0f : GAME_PI;
        }
        e->state7E7 = 2;
        e->value7EC = 24.0f;
        e->speed7F0 = 0.0f;
        e->flags7E8 = 0x80000100;
        e->state2C0 = 0;
        e->valueA8 = 0.0f;
        e->state92++;
        /* fallthrough */
    case 1:
        fn_800E36CC(e);
        e->valueA8 += dt;
        if (e->valueA8 > 360.0f || e->state2C0 != 0 || (e->flags174 & 0x20)
            || e->referenceY + 1500.0f <= e->transform.position.y
            || (e->transform.position.y <= e->referenceY + 40.0f && e->state7E7 == 0)) {
            fn_800FE8C0(e, 3, 0);
        } else if (e->transform.position.y >= e->limit2E0) {
            fn_800FE8C0(e, 3, 0);
        } else {
            /* The original fills this vector but passes a null offset. */
            offset.x = 0.0f;
            offset.y = -10.0f;
            offset.z = 0.0f;
            fn_800FE970(player, e, 0, NULL, 45.0f, 0x10020000, 10);
        }
        break;
    }
    e->value7EC += dt * (e->value7EC > 0.0f ? 1.4f : 0.7f);
}

/* Calls fn_80129D10(0, 0x46) and, if links834[0] is empty, stores the result of fn_800C503C there. */
void fn_800574E8(GameEntity *e) {
    GameWorldObject *object;

    fn_80129D10(0, 0x46);
    if (e->links834[0] == NULL) {
        object = fn_800C503C(0x105, 3, e->value84, 0);
        e->links834[0] = (GameEntity *)object;
        if (object != NULL) {
            object->position90.z = 2.5f;
        }
    }
}

/* State 0 resets the scale and, with state91 set, stores the result of fn_800A1FE0 in objectFE0; otherwise it calls
   fn_800C513C at vector19C, fn_8019BF80 and fn_800A1198. State 1 sets bit 0x80000000 of flags7A8 once fn_800A1DF8
   returns nonzero for objectFE0, or without state91 once valueA4 reaches 9; until then it passes the damage record
   to fn_800DD9A0 while value796 is 0. */
void fn_80057554(GameEntity *e) {
    DamageRecord record = {-1, {0.0f, 0.0f, 0.0f}, {0}, 30.0f, {0}, 1, 0, 0, 3, 10, {0}, 0};
    f32 dt = GAME->value52484;
    GameWorldObject *object;

    e->value7EC = dt * 1.8f;
    switch (e->state92) {
    case 0:
        e->flags7A8 |= 0x10;
        e->flags8C &= ~0x9000;
        e->flags8C &= ~4;
        e->value78 = 1.0f;
        e->value7C = 1.0f;
        e->scale80 = 1.0f;
        if (GAME->flagsAA4 & 0x40000000) {
            e->state91 = 1;
        }
        if (e->state91 != 0) {
            e->objectFE0 = fn_800A1FE0(e, 0);
            if (e->objectFE0 == NULL) {
                e->flags7A8 |= 0x80000000;
            }
            fn_80129D10(0, 0xB3);
            e->value796 = 0;
            e->valueA4 = 0.0f;
        } else {
            object = fn_800C513C(0x126, 1, &e->vector19C);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->value9C = 0.1f;
            }
            e->flags8C &= ~0x9000;
            fn_80129D10(0, 0x70);
            fn_8019BF80(10);
            e->value796 = 0;
            e->valueA4 = 0.0f;
            fn_800A1198(e);
        }
        e->state92++;
        break;
    case 1:
        if (e->state91 != 0) {
            if (fn_800A1DF8(e, e->objectFE0, 1) != 0) {
                e->objectFE0 = NULL;
                e->flags7A8 |= 0x80000000;
            }
        } else {
            e->valueA4 += dt;
            if (e->valueA4 < 9.0f) {
                if (e->value796 == 0) {
                    record.radius = 70.0f;
                    fn_800DD9A0(e, &record);
                }
            } else {
                e->flags7A8 |= 0x80000000;
            }
        }
        break;
    }
}
