#include "game.h"
#include "game_entity.h"

int fn_800E36CC(void* object);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_80036B1C(GameEntity* entity);

/* Moves the entity while fading it out over valueA4 frames, then flags it for removal */
void fn_800355D8(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    f32 alpha;

    entity->flags7A8 |= 0x10;
    switch (entity->state92) {
    case 0:
        entity->state92++;
        entity->valueA4 = (f32)(s32)entity->alpha277 / entity->valueA4;
        break;
    case 1:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->value7B4 * step, entity->transform.rotation.y);
        entity->transform.position.y += entity->angle7B0;
        entity->transform.position.x += entity->value7AC;
        entity->flags7A8 |= 0x20;
        entity->flags8C |= 0x800000;
        fn_80036B1C(entity);
        alpha = (f32)(s32)entity->alpha277;
        if (alpha <= entity->valueA4) {
            entity->flags7A8 |= 0x80000000;
        } else {
            entity->alpha277 = (s32)(alpha - entity->valueA4 * lbl_803381B0->value52484);
        }
        break;
    }
}
