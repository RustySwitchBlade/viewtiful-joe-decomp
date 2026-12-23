#include "game.h"

void fn_801A8ABC(GameEntity *entity, GameVec3 *vector324, GameVec3 *vector330);

/* Passes the vectors (0, 0, 0) and (300, 1200, 300) to fn_801A8ABC and moves on to the next kind90 state. */
void fn_800F76D0(GameEntity *entity)
{
    GameVec3 vector324;
    GameVec3 vector330;

    entity->flags8C |= 0x10;
    entity->alpha277 = 0xE0;
    vector324.x = 0.0f;
    vector324.y = 0.0f;
    vector324.z = 0.0f;
    vector330.x = 300.0f;
    vector330.y = 1200.0f;
    vector330.z = 300.0f;
    fn_801A8ABC(entity, &vector324, &vector330);
    entity->value9E = 1;
    entity->kind90++;
}
