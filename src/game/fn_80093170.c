#include "game.h"

typedef f32 Mtx34[3][4];

/* The record fn_800DD9A0 takes. */
typedef struct {
    s32 id;
    GameVec3 offset;
    u32 pad10[3];
    GameVec3 scale;
    u32 value28;
    u8 bytes2C[4];
    u8 bytes30[4];
    u32 value34;
} HitTable;

void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void PSMTXMultVec(Mtx34 m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
void fn_8019CAC0(void *object);
GameWorldObject *fn_800A1FE0(GameEntity *entity, GameVec3 *position);
GameWorldObject *fn_800A2080(GameEntity *entity, GameVec3 *position);
s32 fn_80129D10(s32 a, s32 b);
s32 fn_800A1DF8(GameEntity *entity, GameWorldObject *object, s32 a);
struct HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power);
void fn_800DD9A0(GameEntity *entity, const void *table);
extern GameEntity lbl_802C6280;

/* lbl_802C6280 holds an entity pointer here, where other entities have valueFAC and maxFAE. */
#define ENTITY_FAC(p) (*(GameEntity **)&(p)->valueFAC)

/* state92 0: places the entity relative to the one at 0x250, if any, and creates objectFE4. state92 1: passes the
 * object to fn_800A1DF8 (state91 set) or counts valueA4 up to 9, then sets bit 0x80000000 of flags7A8. */
void fn_80093170(GameEntity *e) {
    HitTable table = {
        -1, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0 }, { 30.0f, 0.0f, 0.0f }, 1, { 0, 0, 0, 5 }, { 0xA, 0, 0, 0 }, 0
    };
    GameEntity *player = &lbl_802C6280;
    GameEntity *owner = (GameEntity *)e->unk250;
    f32 dt = lbl_803381B0->value52484;
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        e->flags7A8 |= 0x10;
        e->flags8C &= ~0x9004;
        if (owner != NULL) {
            Mtx34 m;

            e->flags8C |= 0x40000;
            e->group794 = owner->group794;
            e->transform.rotation.y = owner->transform.rotation.y;
            fn_800F89C4(m, owner->transform.rotation);
            PSMTXMultVec(m, &e->transform.position, &e->transform.position);
            PSVECAdd(&e->transform.position, &owner->transform.position, &e->transform.position);
            e->flags8C |= 0x1000;
            e->value25C = owner->transform.position.x;
            e->value260 = owner->transform.position.y;
            e->value264 = owner->transform.position.z;
            fn_800EA618(&e->unk250, NULL, 0);
            e->limit2E0 = owner->limit2E0;
            e->referenceY = owner->referenceY;
            if (e->state95 == 3 && ENTITY_FAC(player) == e) {
                ENTITY_FAC(player) = NULL;
            }
        }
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
        e->value78 = e->value7C4;
        e->value7C = e->value7C8;
        e->scale80 = e->value7CC;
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
                    fn_800FE970(player, e, 0, NULL, 50.0f, 0x22800, 10);
                    if (e->state95 != 3) {
                        fn_800DD9A0(e, &table);
                    }
                }
            } else {
                e->flags7A8 |= 0x80000000;
            }
        }
        break;
    }
}
