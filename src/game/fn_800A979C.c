#include "game.h"

extern GameVec3 lbl_802C62E0;
void fn_800AA2FC(GameEntity *, s32, s32);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECScale(GameVec3 *src, GameVec3 *dst, f32 scale);
s32 fn_800A9F7C(GameEntity *);
void fn_800AA1F0(GameEntity *, s32, s32, s32, u32, s32);
u32 fn_8019D630(void);
s32 fn_80129E1C(GameEntity *, s32, s32);
void fn_80032FC0(GameVec3 *a, GameVec3 *b, GameVec3 *out);

void fn_800A979C(GameEntity *entity)
{
    GameVec3 direction;

    fn_800AA2FC(entity, 0, 1);
    PSVECAdd(&entity->transform.position, &entity->offset268, &entity->transform.position);
    entity->offset268.y -= 0.3f;
    if (entity->offset268.y <= 0.0f) {
        entity->valueA4 = 0.0f;
        entity->valueA8 = 0.0f;
        fn_800AA1F0(entity, 3, fn_800A9F7C(entity), 0, entity->value84, 0);
        fn_80129E1C(entity, (u8)(fn_8019D630() % 7), 1);
        fn_80032FC0(&lbl_802C62E0, &entity->transform.position, &direction);
        fn_800EA3D0(&direction, &direction);
        PSVECScale(&direction, (GameVec3 *)&entity->value7AC, 20.0f);
        fn_80129E1C(entity, 0x2E, 1);
        entity->flags8C &= ~0x8000;
        entity->state93 = 0;
        entity->state92++;
    }
}
