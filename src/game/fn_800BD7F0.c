#include "game.h"
#include "game_entity.h"

void fn_800FE8C0(GameEntity *, s32, s32);

/* Lowers alpha277 by 12 per time step, or calls fn_800FE8C0 once it is 12 or less. */
void fn_800BD7F0(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;

    if (entity->alpha277 <= 12.0f) {
        fn_800FE8C0(entity, 3, 0);
    } else {
        entity->alpha277 -= step * 12.0f;
    }
}
