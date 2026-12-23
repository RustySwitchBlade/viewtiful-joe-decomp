#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void memset();
f64 fn_801B5398(f32 angle);
f64 fn_801B527C(f64 angle);
void fn_800FE8C0(GameEntity *entity, s32, s32);

void fn_80078F90(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameVec3 move;

    memset(&move, 0, sizeof(move));
    AT(f32, entity, 0x7EC) = dt * 1.8f;
    switch (entity->state91) {
    case 0:
        entity->flags7A8 &= ~0x80000000;
        AT(f32, entity, 0x26C) += 0.05f;
        move.y = fn_801B5398(AT(f32, entity, 0x26C)) * 0.7f;
        entity->transform.position.y -= 0.0001f;
        AT(GameVec3, entity, 0x7AC) = entity->transform.position;
        break;
    case 1:
        AT(f32, entity, 0x270) += 0.05f;
        move.z = fn_801B527C(AT(f32, entity, 0x270)) * 0.7f;
        AT(f32, entity, 0x7EC) = 4.0f;
        if (--entity->index9C < 0) {
            fn_800FE8C0(entity, 3, 0);
        }
        break;
    }
    entity->transform.position.x += move.x;
    entity->transform.position.y += move.y;
    entity->transform.position.z += move.z;
}
