#include "game.h"

GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f,
                        u8 group);
void fn_800FE8D8(GameEntity *, int, int, int, int);

void fn_8014CF18(GameVec3 *position, int kind, f32 rotationY, f32 value, f32 offset)
{
    GameEntity *entity;

    entity = fn_8009F3C4(-1, 0x6B707, 0x7E, kind, 8, rotationY, position->x, position->y, position->z, 0x202, 0xFF,
                         0);
    if (entity != NULL) {
        fn_800FE8D8(entity, 1, 1, 1, 0);
        entity->referenceY = -32000.0f;
        entity->flags7E8 = 0x80000100;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 = 0x82000100;
        } else {
            entity->flags7E8 = 0x81000100;
        }
        entity->value7D1 = 1;
        entity->value7EC = value;
        entity->speed7F0 = 0.0f;
        entity->flags7A8 |= 0x10;
        entity->flags7A8 &= ~1;
        entity->offset268.x = offset;
    }
}
