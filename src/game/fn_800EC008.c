#include "game.h"

extern GameEntity lbl_802C6280;
void fn_800FE8C0(GameEntity *, s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

void fn_800EC008(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 offset;
    f32 grow = dt * 0.12f;

    entity->value78 += grow;
    entity->value7C = dt * 0.6f + entity->value7C;
    entity->scale80 += grow;
    if (entity->value7C >= 3.0f) {
        entity->value7C = 1.0f;
    }
    if (entity->scale80 >= 3.5f) {
        fn_800FE8C0(entity, 2, 0);
        return;
    }
    offset.x = 0.0f;
    offset.y = 20.0f;
    offset.z = 50.0f;
    fn_800FE970(player, entity, 0, &offset, 30.0f, 0x800, 3);
    offset.x = 0.0f;
    offset.y = 20.0f;
    offset.z = -50.0f;
    fn_800FE970(player, entity, 0, &offset, 30.0f, 0x800, 3);
}
