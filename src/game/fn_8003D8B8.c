#include "game_entity.h"

extern void (*lbl_802169D8[])(GameEntity* entity);
extern u8 lbl_80216B08[];
void fn_800067D0(s8 group, u32 flag, GameVec3* position, GameVec3* rotation, GameVec3* a,
                 GameVec3* b, int c, int d);
void fn_8003B5FC(GameVec3* offset, int a, int b, int c, int d, int e);
void fn_800DD9A0(GameEntity* entity, const void* table);

void fn_8003D8B8(GameEntity* entity) {
    GameVec3 offset;

    offset = entity->vector19C;
    entity->flagsD8 &= ~0x100;
    lbl_802169D8[entity->state91](entity);
    if (entity->state1041 == 1) {
        offset.x = 0.0f;
        offset.y = 80.0f;
        offset.z = 0.0f;
        fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                    &entity->transform.rotation, &offset, &offset, 0, 0);
        fn_8003B5FC(&offset, 2, 0x28, 0x3C, 0x28, 0x248);
        fn_800DD9A0(entity, lbl_80216B08);
    }
}
