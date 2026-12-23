#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, s32, u8, u8, f32, f32, f32, f32);

void fn_800BDDC8(GameEntity *entity, GameVec3 *offsets, s32 count)
{
    f32 sizes[3] = { 4.0f, 4.0f, 6.0f };
    s32 size;
    s16 i;
    GameEntity *part;
    GameEntity **parts;

    size = entity->state94 == 0xD0;
    if (entity->state94 == 0xD8) {
        size = 2;
    }
    for (i = 0; i < count; i++) {
        offsets[i].x *= entity->value78 / sizes[size];
        offsets[i].y *= entity->value78 / sizes[size];
        offsets[i].z *= entity->value78 / sizes[size];
        part = fn_8009F4E8(-1, 0x4006B707, 0xFF, 0, 0xFF, 0x202, 0xFF, 0, 0.0f, AT(f32, entity, 0x184) + offsets[i].x,
                           AT(f32, entity, 0x188) + offsets[i].y, AT(f32, entity, 0x18C) + offsets[i].z);
        parts = (GameEntity **)((u8 *)entity + 0x1060);
        *(GameEntity **)((u8 *)parts + (i << 2)) = part;
        if (part != NULL) {
            AT(GameVec3, part, 0x7AC) = offsets[i];
            AT(s16, part, 0xFAC) = 100;
            AT(s16, part, 0x9B6) = i;
        }
    }
}
