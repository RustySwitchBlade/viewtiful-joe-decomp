#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(GameEntity *entity, s32, s32);

void fn_800F84A0(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *carried = AT(GameEntity *, entity, 0x808);

    switch (entity->state91) {
    case 0:
        entity->transform.position.x -= dt * 4.0f;
        carried->transform.position = entity->transform.position;
        carried->transform.position.y = entity->transform.position.y - 150.0f;
        if (entity->transform.position.x < 0.0f) {
            entity->transform.position.x = 0.0f;
            entity->state91++;
        }
        break;
    case 1:
        carried->transform.position = entity->transform.position;
        carried->transform.position.y = entity->transform.position.y - 150.0f;
        entity->index9C++;
        if (AT(s16, carried, 0x6EA) > 0 || entity->index9C > 300) {
            carried->flags7A8 |= 1;
            AT(GameEntity *, entity, 0x808) = NULL;
            entity->state91++;
        }
        break;
    case 2:
        entity->transform.position.x -= dt * 4.0f;
        if (entity->transform.position.x < -500.0f) {
            fn_800FE8C0(entity, 2, 0);
        }
        break;
    }
}
