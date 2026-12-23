#include "game.h"

extern GameVec3 lbl_802C62E0;
void PSVECScale(GameVec3 *src, GameVec3 *dst, f32 scale);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *a_b);

void fn_800A8E34(GameEntity *entity)
{
    GameVec3 direction;
    f32 dt = lbl_803381B0->value52484;

    entity->flags7A8 |= 0x10;
    entity->timer9D4 = dt * 8.0f + entity->timer9D4;
    if (*(f32 *)((u8 *)entity->objectFE0 + 0xB4) < 3.0f) {
        fn_800EA3D0((GameVec3 *)&entity->value7C4, &direction);
        PSVECScale(&direction, &direction, 1000.0f);
        PSVECAdd(&lbl_802C62E0, &direction, &entity->transform.position);
        PSVECSubtract(&entity->transform.position, &lbl_802C62E0, &entity->target7B8);
        *(u32 *)&entity->owner1068->valueA1C |= 0x40;
        *(f32 *)((u8 *)entity->objectFE0 + 0xB4) = 1.0f;
        entity->state93 = 0;
        entity->valueA8 = 0.0f;
        entity->state92++;
    } else {
        fn_800EA3D0((GameVec3 *)&entity->value7C4, &direction);
        PSVECScale(&direction, &direction, entity->timer9D4);
        PSVECAdd(&entity->owner1068->transform.position, &direction, &entity->transform.position);
        *(f32 *)((u8 *)entity->objectFE0 + 0xB4) -= 3.0f;
    }
}
