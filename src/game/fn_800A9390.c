#include "game.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void PSVECScale(GameVec3 *src, GameVec3 *dst, f32 scale);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
f32 fn_80032DE0(GameEntity *entity);
void fn_80032FC0(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
extern GameVec3 lbl_802C62E0;

void fn_800A9390(GameEntity *entity)
{
    GameVec3 step;

    PSVECScale((GameVec3 *)&entity->value7AC, &step, lbl_803381B0->value52484);
    PSVECAdd(&entity->transform.position, &step, &entity->transform.position);
    if (entity->state91 >= 2 && entity->state91 <= 5) {
        if (ABS(fn_80032DE0(entity)) > 300.0f) {
            fn_80032FC0(&lbl_802C62E0, &entity->transform.position, &step);
            fn_800EA3D0(&step, &step);
            PSVECScale(&step, (GameVec3 *)&entity->value7AC, 20.0f);
        } else if (entity->state95 == 9) {
            entity->state95 = 10;
        } else {
            entity->state91 = 0;
        }
    } else if (entity->state95 == 9) {
        if (ABS(fn_80032DE0(entity)) > 800.0f) {
            fn_80032FC0(&lbl_802C62E0, &entity->transform.position, &step);
            fn_800EA3D0(&step, &step);
            PSVECScale(&step, (GameVec3 *)&entity->value7AC, 20.0f);
        } else {
            entity->state95 = 10;
        }
    }
    if (entity->valueA4 > 360.0f || entity->transform.position.y > 1500.0f ||
        entity->transform.position.y < -200.0f) {
        entity->flags7A8 |= 0x10;
        entity->flags8C &= ~0x1000;
        *(u32 *)((u8 *)entity->objectFE0 + 0x10C) = 0x01040100;
        entity->state93 = 0;
        entity->valueA4 = 0.0f;
        entity->state92++;
    }
}
