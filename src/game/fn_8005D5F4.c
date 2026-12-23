#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

GameEntity *fn_8009F3C4(s32 a, s32 type, s32 b, s32 c, s32 d, s32 e, f32 rotationY, f32 x, f32 y, f32 z,
                        u8 f, u8 group);
void fn_800FE8C0(GameEntity *entity, s32, s32);

void fn_8005D5F4(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *spark;
    u32 i;

    for (i = 0; i < 5; i++) {
        spark = fn_8009F3C4(-1, 0x162007, 0x55, 0, 0xFF, 0x202, 1.5707964f, 0.0f,
                            entity->transform.position.y + 100.0f + (f32)(i * 200),
                            player->transform.position.z - 300.0f + (f32)(i * 150), AT(u8, entity, 0x831),
                            AT(u8, entity, 0x794));
        if (spark != NULL) {
            spark->transform.rotation.x = -1.5707964f;
            AT(GameVec3, entity, 0x25C) = entity->transform.position;
            spark->value78 = 0.3f;
            spark->value7C = 0.3f;
            spark->scale80 = 0.3f;
            AT(f32, spark, 0x2D4) = AT(f32, player, 0x2D4);
            AT(f32, spark, 0x7F0) = 3.0f;
            fn_800FE8C0(spark, 1, 1);
        }
    }
}
