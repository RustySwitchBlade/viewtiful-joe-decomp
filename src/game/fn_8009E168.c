#include "game.h"

/* The entity fields this function uses. */
typedef struct Entity {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x94 - 0x88];
    u8 state94;
    u8 pad95[0x19C - 0x95];
    GameVec3 position19C;
    u8 pad1A8[0x9E8 - 0x1A8];
    f32 timer9E8;
    u8 pad9EC[0xFB8 - 0x9EC];
    struct WorldObject* objectFB8;
    struct WorldObject* objectFBC;
} Entity;

typedef struct WorldObject {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    u8 pad64[0x98 - 0x64];
    f32 value98;
    u8 pad9C[0xD4 - 0x9C];
    s16 valueD4;
} WorldObject;

Entity* fn_8009F844(s32 state);
WorldObject* fn_800C503C(int type, int a, u32 b, int c);
f32 fn_800E9124(const GameVec3* a, const GameVec3* b);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSVECAdd(GameVec3* a, GameVec3* b, GameVec3* out);
void PSMTXMultVec(GameMatrix m, GameVec3* in, GameVec3* out);

/* For an entity of type 0xB1 (state94): creates one object of type 0x2C7 for this entity and one for
   the entity of type 0xB7, and every time timer9E8 runs out an object of type 0x342 whose vector58
   gets 3 more towards that entity. */
void fn_8009E168(Entity* e) {
    f32 dt = lbl_803381B0->value52484;
    Entity* target = fn_8009F844(0xB7);
    WorldObject* object;
    GameVec3 offset;
    GameVec3 rotation = {0.0f, 0.0f, 0.0f};
    GameMatrix m;

    if (e->state94 != 0xB1) {
        return;
    }
    if (e->objectFB8 == NULL) {
        object = fn_800C503C(0x2C7, 4, e->value84, 0);
        e->objectFB8 = object;
        if (object != NULL) {
            object->valueD4 = -1;
            object->position.x = -3.0f;
            object->position.y = 75.0f;
            object->position.z = 6.0f;
            e->objectFB8 = object;
        }
    }
    if ((lbl_803381B0->flagsA8C & 0x2000) && target != NULL && e->objectFBC == NULL) {
        object = fn_800C503C(0x2C7, 4, target->value84, 0);
        e->objectFBC = object;
        if (object != NULL) {
            object->valueD4 = -1;
            object->position.x = 38.0f;
            object->position.y = 110.0f;
            object->position.z = 32.0f;
            object->value98 = 1.25f;
            e->objectFBC = object;
        }
    }
    e->timer9E8 -= dt;
    if (e->timer9E8 < 0.0f) {
        e->timer9E8 = 30.0f;
        offset.x = 0.0f;
        offset.y = 100.0f;
        offset.z = -15.0f;
        object = fn_800C503C(0x342, 1, e->value84, 0);
        if (object != NULL && target != NULL) {
            object->valueD4 = -1;
            PSVECAdd(&object->position, &offset, &object->position);
            rotation.x = fn_800E9124(&e->position19C, &target->position19C);
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 3.0f;
            fn_800F89C4(m, rotation);
            PSMTXMultVec(m, &offset, &offset);
            object->vector58.x += offset.x;
            object->vector58.y -= offset.y;
            object->vector58.z += offset.z;
        }
    }
}
