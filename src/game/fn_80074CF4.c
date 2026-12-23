#include "game.h"

extern GameVec3 lbl_802C641C;
extern f32 lbl_802C6420[];
f32 fn_800E90EC(GameVec3 *a, GameVec3 *b);
f32 sqrtf(f32);
void fn_800FE8C0(GameEntity *, s32, s32);
u8 *fn_800C513C(s32 id, s32 tag, GameVec3 *position);
void fn_800C52FC(u8 *effect, u32 a, int b, int c, int d, f32 e, f32 f, f32 g, f32 h);

void fn_80074CF4(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameVec3 position;
    u8 *effect;

    if (*(s16 *)((u8 *)entity + 0x6EA) > 0) {
        fn_800FE8C0(entity, 3, 0);
    }
    if (entity->state94 != 0x34) {
        return;
    }
    if (entity->state95 != 1) {
        return;
    }
    if (!(sqrtf(fn_800E90EC(&lbl_802C641C, &entity->vector19C)) > 500.0f) &&
        !(sqrtf(lbl_802C6420[0] - entity->vector19C.y) > 500.0f)) {
        entity->valueA4 += dt;
        if (entity->valueA4 > 60.0f) {
            entity->valueA4 = 0.0f;
            position.x = entity->vector19C.x;
            position.y = entity->vector19C.y - 30.0f;
            position.z = entity->vector19C.z;
            effect = fn_800C513C(0x29D, 0x29, &position);
            if (effect != NULL) {
                fn_800C52FC(effect, 0, 0xFE, 0x10, 0, 1.0f, 1.0f, 0.0f, 0.0f);
            }
        }
    }
}
