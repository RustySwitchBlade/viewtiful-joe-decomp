#include "game.h"

typedef f32 Mtx34[3][4];

/* The position at 0x25C, which the shared GameEntity header keeps as three floats. */
typedef struct {
    u8 pad[0x25C];
    GameVec3 position25C;
} Entity25C;
#define POSITION25C(e) (((Entity25C *)(e))->position25C)

GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);
f32 fn_800E9124(GameVec3 *, GameVec3 *);
void PSMTXMultVec(Mtx34 m, GameVec3 *src, GameVec3 *dst);
void PSVECScale(GameVec3 *src, GameVec3 *dst, f32 scale);

/* Creates an entity at the offset a, turned by the matrix and scaled, from the entity's position, and turns it
 * toward the point at the offset b. */
void fn_80080BF4(GameEntity *entity, Mtx34 m, GameVec3 *a, GameVec3 *b) {
    GameVec3 offset;
    GameEntity *shot;

    PSMTXMultVec(m, a, &offset);
    PSVECScale(&offset, &offset, entity->scale80);
    if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
        shot = fn_8009F4E8(-1, 0x162017, 0x2D, 0, 0xFF, 0x202, 0.0f,
                           entity->transform.position.x + offset.x, entity->transform.position.y + offset.y,
                           entity->transform.position.z + offset.z, entity->value831, entity->group794);
    } else {
        shot = fn_8009F4E8(-1, 0x162013, 0x2D, 0, 0xFF, 0x202, 0.0f,
                           entity->transform.position.x + offset.x, entity->transform.position.y + offset.y,
                           entity->transform.position.z + offset.z, entity->value831, entity->group794);
    }
    if (shot != NULL) {
        shot->flags7A8 &= ~1;
        PSMTXMultVec(m, b, &offset);
        PSVECScale(&offset, &offset, entity->scale80);
        offset.x += entity->transform.position.x;
        offset.y += entity->transform.position.y;
        offset.z += entity->transform.position.z;
        shot->owner7A4 = entity;
        shot->transform.rotation.x = -fn_800E9124(&shot->transform.position, &offset);
        shot->transform.rotation.y = 0.0f;
        shot->transform.rotation.z = 0.0f;
        POSITION25C(shot) = entity->transform.position;
        shot->value260 += 60.0f;
        shot->referenceY = -32000.0f;
    }
}
