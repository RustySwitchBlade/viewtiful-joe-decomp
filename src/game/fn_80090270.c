#include "game.h"

/* Entity field game_entity.h does not name. */
typedef struct {
    u8 pad0[0x2D0];
    s32 value2D0;
} SpawnEntity;

GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);

/* Makes the entity whose type bit 0 of state95 selects, fills its value7AC, target7B8 and index9C from the tables here
   and keeps it in owner1060. Then sets valueFAC, clears 0x700 in flags8C and steps kind90. */
void fn_80090270(GameEntity *e) {
    u8 types[2] = {0x9C, 0x9D};
    GameVec3 positions[2] = {{170.0f, 117.0f, 4495.0f}, {-151.0f, 117.0f, 4495.0f}};
    GameVec3 target = {-1.57079637f, 0.0f, 0.5f};
    s16 indices[2] = {2, 3};
    GameEntity *child;

    child = fn_8009F3C4(-1, 0x6B707, types[e->state95 & 1], e->state95, ((SpawnEntity *)e)->value2D0, 0.0f,
                        e->transform.position.x + 10.0f, e->transform.position.y + 210.0f,
                        e->transform.position.z - 10.0f, 0x202, 0xFF, 0);
    if (child != NULL) {
        *(GameVec3 *)&child->value7AC = positions[e->state95 & 1];
        child->target7B8 = target;
        child->index9C = indices[e->state95 & 1];
        child->value9E = -1;
        child->flagsA14 |= 0xE0000000;
        child->flags7A8 |= 0x20;
        child->flags8C |= 0x700;
        child->timer9D8 = -30.0f;
        child->valueA4 = 0.4f;
        child->index9C = indices[e->state95 & 1];
        e->valueFAC = 500;
        e->flags8C &= ~0x700;
        e->owner1060 = child;
        e->kind90++;
    }
}
