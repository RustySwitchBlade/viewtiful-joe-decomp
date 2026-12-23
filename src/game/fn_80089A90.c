#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(GameEntity *entity, s32, s32);

void fn_80089A90(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *owner = AT(GameEntity *, entity, 0x250);

    if (entity->state95 & 1) {
        entity->transform.rotation.z += dt * 0.032724924f;
    } else {
        entity->transform.rotation.z -= dt * 0.032724924f;
    }
    while (entity->transform.rotation.z >= 3.1415927f) {
        entity->transform.rotation.z -= 6.2831855f;
    }
    while (entity->transform.rotation.z <= -3.1415927f) {
        entity->transform.rotation.z += 6.2831855f;
    }
    if (entity->state95 <= 1) {
        entity->flags8C |= 4;
        return;
    }
    switch (entity->state92) {
    case 0:
        if ((AT(u32, entity, 0x7D8) & 0xFFFF0000) != (*(u32 *)&owner->kind90 & 0xFFFF0000)) {
            entity->state92++;
        }
        break;
    case 1:
        entity->state92++;
        entity->flags8C = (entity->flags8C & ~0x700) | 0x10;
    case 2:
        if ((u8)(AT(u8, entity, 0x277) -= 8) <= 7) {
            fn_800FE8C0(entity, 3, 0);
        }
        break;
    }
}
