#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0
#define PI 3.1415927f
#define TAU 6.2831855f

/* The record fn_800DD9A0 takes. */
typedef struct {
    s32 id;
    GameVec3 offset;
    GameVec3 rotation;
    GameVec3 scale;
    u32 value28;
    u8 bytes2C[4];
    u8 bytes30[4];
    u32 value34;
} HitTable;

extern GameEntity lbl_802C6280;

void fn_8019CAC0(void *object);
GameWorldObject *fn_800A1FE0(GameEntity *entity, GameVec3 *position);
GameWorldObject *fn_800A2080(GameEntity *entity, GameVec3 *position);
s32 fn_80129D10(s32 a, s32 b);
s32 fn_800A1DF8(GameEntity *entity, GameWorldObject *object, s32 a);
struct HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power);
void *fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800FE8C0(GameEntity *, s32, s32);
s32 fn_8019D630(void);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);

/* state92 0: replaces objectFE0 by a new objectFE4. state92 1: passes that object to fn_800A1DF8 (state91 set) or
 * counts valueA4 up to 9, then sets bit 0x80000000 of flags7A8. */
void fn_800BCA34(GameEntity *e) {
    HitTable table = {
        -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f }, 1, { 0, 0, 0, 3 }, { 10, 0, 0, 0 }, 0
    };
    GameEntity *player = &lbl_802C6280;
    f32 dt = GAME->value52484;
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        e->flags7A8 |= 0x10;
        e->flags8C &= ~0x9004;
        if (e->objectFE0 != NULL) {
            fn_8019CAC0(e->objectFE0);
            e->objectFE0 = NULL;
        }
        if (e->state91) {
            object = fn_800A1FE0(e, NULL);
            fn_80129D10(0, 0xB3);
        } else {
            object = fn_800A2080(e, NULL);
            fn_80129D10(0, 0x70);
        }
        if (object == NULL) {
            e->flags7A8 |= 0x80000000;
        }
        e->objectFE4 = object;
        e->valueA4 = 0.0f;
        e->value796 = 0;
        e->state92++;
        break;
    case 1:
        if (e->state91) {
            if (fn_800A1DF8(e, e->objectFE4, 1)) {
                e->objectFE4 = NULL;
                e->flags7A8 |= 0x80000000;
            }
        } else {
            e->valueA4 += dt;
            if (e->valueA4 < 9.0f) {
                if (e->value796 == 0) {
                    table.scale.x = 50.0f;
                    fn_800DD9A0(e, &table);
                    fn_800FE970(player, e, 0, NULL, table.scale.x, 0x22800, 10);
                }
            } else {
                e->flags7A8 |= 0x80000000;
            }
        }
        break;
    }
}

void fn_800BCC44(GameEntity *e) {
    fn_800FE8C0(e, 3, 0);
}

void fn_800BCC6C(GameEntity *e) {
    fn_800FE8C0(e, 3, 0);
}

void fn_800BCC94(void) {
}

/* Creates one type 0x248 object at a point around the entity: an offset turned by a random multiple of 0.196
 * about x. The offset's length and the object's position90.z depend on flagsAA4, value52453 and flags174. */
void fn_800BCC98(GameEntity *e) {
    GameVec3 from;
    GameVec3 to;
    GameMatrix matrix;
    GameVec3 offset;
    GameVec3 rotation;
    GameWorldObject *object;

    offset.x = 0.0f;
    offset.y = 0.0f;
    if ((GAME->flagsAA4 & 0x40000000) && GAME->value52453 != 0) {
        offset.z = (e->flags174 & 0x80) ? 180.0f : 120.00001f;
    } else {
        offset.z = 90.0f;
    }
    rotation.x = -((fn_8019D630() & 0xF) * 0.19634955f);
    while (rotation.x >= PI) {
        rotation.x -= TAU;
    }
    while (rotation.x <= -PI) {
        rotation.x += TAU;
    }
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    fn_800F89C4(matrix, rotation);
    PSMTXMultVec(matrix, &offset, &offset);
    to.x = e->transform.position.x + offset.x;
    to.y = e->transform.position.y + offset.y;
    to.z = e->transform.position.z + offset.z;
    from.x = e->transform.position.x;
    from.y = e->transform.position.y;
    from.z = e->transform.position.z;
    rotation.x = fn_800E9124(&from, &to);
    fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, &offset, &offset,
                NULL, 0);
    object = fn_800C513C(0x248, 1, &offset);
    if (object != NULL) {
        object->flagsD0 |= 0x4000;
        if ((GAME->flagsAA4 & 0x40000000) && GAME->value52453 != 0) {
            object->position90.z = (e->flags174 & 0x80) ? 5.5f : 2.8f;
        } else {
            object->position90.z = 1.6f;
        }
        object->flags10C = 0x1040100;
        object->vector74.z = rotation.x;
        while (object->vector74.z >= PI) {
            object->vector74.z -= TAU;
        }
        while (object->vector74.z <= -PI) {
            object->vector74.z += TAU;
        }
        if (fn_8019D630() & 1) {
            object->flagsD0 |= 2;
        }
    }
}
