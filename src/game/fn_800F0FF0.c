#include "game.h"

void fn_800FE8C0(GameEntity *, s32, s32);

void fn_800F0FF0(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *owner = *(GameEntity **)&entity->unk250;
    u32 type;

    if (owner == NULL) {
        fn_800FE8C0(entity, 2, 0);
    } else {
        type = *(u32 *)&owner->kind90 & 0xFFFF0000;
        if (type == 0x01230000) {
            if (owner->state92 > 9) {
                fn_800FE8C0(entity, 2, 0);
            }
        } else if (owner->state92 > 3) {
            fn_800FE8C0(entity, 2, 0);
        } else if (type != 0x011C0000 && type != 0x011D0000) {
            fn_800FE8C0(entity, 2, 0);
        }
    }
    entity->transform.rotation.x = entity->valueA4 * dt + entity->transform.rotation.x;
    while (entity->transform.rotation.x >= 3.1415927f) {
        entity->transform.rotation.x -= 6.2831855f;
    }
    while (entity->transform.rotation.x <= -3.1415927f) {
        entity->transform.rotation.x += 6.2831855f;
    }
}
