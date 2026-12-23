#include "game.h"

extern f32 lbl_8033810C;
u32 fn_8019D630(void);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_8006364C(GameEntity *entity)
{
    s8 angle;

    switch (entity->state92) {
    case 0:
        entity->state92++;
        entity->valueA4 = 0.0f;
        break;
    case 1:
        angle = (s8)fn_8019D630() % 20;
        entity->transform.rotation.z = angle * 3.1415927f / 180.0f;
        entity->valueA4 += lbl_8033810C;
        if (entity->valueA4 >= 5.0f) {
            entity->transform.rotation.z = 0.0f;
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        entity->valueA4 += lbl_8033810C;
        if (entity->valueA4 >= 10.0f) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
