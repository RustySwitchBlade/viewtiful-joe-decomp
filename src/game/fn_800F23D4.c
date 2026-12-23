#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

f32 fn_800E90EC(GameVec3 *a, GameVec3 *b);
f32 sqrtf(f32 x);
u8 *fn_800C513C(s32 type, s32 a, GameVec3 *position);
void fn_800C52FC(u8 *effect, u32 a, s32 b, s32 c, s32 d, f32 e, f32 f, f32 g, f32 h);

void fn_800F23D4(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameVec3 pos;
    s32 type;
    u8 *spark;
    u8 *info;

    if (entity->state95 == 1 && entity->transform.position.y < AT(f32, lbl_803381B0, 0x52424)) {
        return;
    }
    if (sqrtf(fn_800E90EC((GameVec3 *)((u8 *)&lbl_802C6280 + 0x19C), (GameVec3 *)((u8 *)entity + 0x19C))) > 500.0f) {
        return;
    }
    if (sqrtf(AT(f32, &lbl_802C6280, 0x1A0) - AT(f32, entity, 0x1A0)) > 1000.0f) {
        return;
    }
    entity->valueA4 += dt;
    if (entity->valueA4 > AT(f32, entity, 0xB0)) {
        pos.x = AT(f32, entity, 0x19C);
        pos.y = AT(f32, entity, 0x1A0);
        pos.z = AT(f32, entity, 0x1A4);
        entity->valueA4 = 0.0f;
        type = 0x29D;
        if (entity->state95 == 3) {
            type = 0x332;
        }
        spark = fn_800C513C(type, 0x29, &pos);
        if (spark == NULL) {
            return;
        }
        info = spark + 0x114;
        fn_800C52FC(spark, 0, 0xFE, 0x10, 0, 1.0f, 1.0f, 0.0f, 0.0f);
        if (entity->state95 == 0) {
            AT(u8, spark, 0xCA) = 0;
        }
        if (entity->state95 == 1) {
            AT(u8, spark, 0xCA) = 1;
        }
        if (entity->state95 == 2) {
            AT(u8, spark, 0xCA) = 2;
            AT(u16, info, 0x14) = AT(u16, entity, 0xA2);
        }
        if (entity->state95 == 3) {
            AT(u8, spark, 0xCA) = 3;
        }
    }
}
