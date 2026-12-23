#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void fn_800AC39C(GameEntity *entity);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);

/* State handler, switched on 0x92: starts at y 1000 and moves in z by offset268, calling fn_800AC39C each time
   valueA4 passes a limit, until the distance in timer9D4 passes twice the wrap period; then moves on while
   alpha277 counts down. State 3 moves in x and turns while alpha277 counts down. */
void fn_800AB000(GameEntity *e)
{
    f32 dt = lbl_803381B0->value52484;

    e->valueA4 += dt;
    switch (e->state92) {
    case 0:
        e->transform.position.y = 1000.0f;
        if (e->mode9BA != 0) {
            e->transform.rotation.y = 3.1415927f;
            e->offset268.z = -10.0f;
        } else {
            e->transform.rotation.y = 0.0f;
            e->offset268.z = 10.0f;
        }
        e->flags8C |= 0x9000;
        e->valueA4 = 0.0f;
        e->timer9D4 = 0.0f;
        e->state92 = 1;
    case 1:
        e->transform.position.z += e->offset268.z * dt;
        if (e->index9B8 == 0) {
            if (e->valueA4 > 18.0f) {
                fn_800AC39C(e);
                e->valueA4 = 0.0f;
            }
        } else {
            if (e->valueA4 > 9.0f) {
                fn_800AC39C(e);
                e->valueA4 = 0.0f;
            }
        }
        e->timer9D4 += ABS(e->offset268.z * dt);
        if (e->timer9D4 > lbl_803381B0->period * 2.0f) {
            e->flags8C |= 0x10;
            e->flags8C &= ~0x9000;
            e->flags7A8 |= 0x10;
            e->object774->flagsD0 |= 0x1000;
            e->state92 = 2;
        }
        break;
    case 2:
        e->transform.position.z += e->offset268.z * dt * 3.0f;
        e->transform.position.y += dt * 10.0f;
        if (e->alpha277 <= 6) {
            e->alpha277 = 0;
            fn_800FE8C0(e, 3, 0);
        } else {
            e->alpha277 -= 7;
        }
        break;
    case 3:
        e->flags7A8 &= ~1;
        e->transform.position.x -= dt * 20.0f;
        e->transform.rotation.y += dt * 0.08726646f;
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (e->alpha277 <= 6) {
            e->alpha277 = 0;
            fn_800FE8C0(e, 3, 0);
        } else {
            e->alpha277 -= 7;
        }
        break;
    }
}
