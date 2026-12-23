#include "game.h"
#include "game_entity.h"

/* The node an entity's value84 points at (fn_8019D610 with count 0 returns it as is); it starts with its matrix. */
typedef struct ModelNode {
    GameMatrix matrix;
    u8 pad30[0x60 - 0x30];
    GameVec3 position60;
} ModelNode;

typedef struct Target {
    u8 pad0[0x1260];
    u16 mode1260;
} Target;

typedef struct Walker {
    u8 pad0[0x790];
    u32 flags790;
    u8 pad794[0x9B4 - 0x794];
    u16 mode9B4;
    u8 pad9B6[0x109C - 0x9B6];
    Target *target109C;
} Walker;

void *fn_800A2080(GameEntity *, GameVec3 *);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800D75D4(s32);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void fn_800FE8C0(Walker *, s32, s32);
void fn_80129D10(s32, s32);
ModelNode *fn_8019D610(u32, s32);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);

void fn_8008BD1C(GameEntity *e)
{
    GameVec3 zero;

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    if (e->flags790 & 0x1000) fn_800D75D4(0xC);
    if (e->state94 == 0x9E) fn_800D75D4(0x10);
    fn_800A2080(e, &zero);
    fn_80129D10(0, 0x5F);
    e->flags8C &= 0xFFFF6FFF;
    e->flags7A8 |= 0x80000000;
}

void fn_8008BDB8(void)
{
}

/* Sets the entity's target, copies the target's mode and requests state (1, 2). */
void fn_8008BDBC(Walker *e, Target *target)
{
    e->target109C = target;
    e->mode9B4 = target->mode1260;
    e->flags790 |= 0x08000000;
    fn_800FE8C0(e, 1, 2);
}

/* Creates a type 0x22C world object at a point offset from the entity's model node. */
void fn_8008BE04(GameEntity *e)
{
    ModelNode *node = fn_8019D610(e->value84, 0);
    GameWorldObject *object;
    GameVec3 pos;

    pos.x = node->position60.x;
    pos.y = node->position60.y + 40.0f;
    pos.z = node->position60.z + 40.0f;
    PSMTXMultVec(node->matrix, &pos, &pos);
    object = fn_800C513C(0x22C, 1, &pos);
    if (object != NULL) {
        object->flagsD0 |= 0x2000;
        object->value9C = 0.1f;
    }
}

/* Moves pos by distance along the direction that yaw gives. */
void fn_8008BE94(GameVec3 *pos, f32 distance, f32 yaw)
{
    GameVec3 dir;
    GameVec3 rotation;
    GameMatrix m;

    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = distance;
    rotation.x = 0.0f;
    rotation.y = yaw;
    rotation.z = 0.0f;
    fn_800F89C4(m, rotation);
    PSMTXMultVec(m, &dir, &rotation);
    pos->x += rotation.x;
    pos->y += rotation.y;
    pos->z += rotation.z;
}
