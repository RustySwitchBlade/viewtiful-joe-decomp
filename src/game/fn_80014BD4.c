#include "game.h"
#include "game_entity.h"

f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
int fn_80013800(GameEntity* entity, int a);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

void fn_80014BD4(GameEntity* entity, int mode, f32 distance) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    int direction = (entity->flags98 & 3) << 2;

    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                entity->transform.rotation.y, step * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    switch (entity->state93) {
    case 0:
        if (entity->state94 == 0xF || entity->state94 == 0x81) {
            fn_800E348C(entity, 0x8A, direction, 1, 6);
        } else {
            fn_800E348C(entity, 2, direction, 1, 6);
        }
        entity->state93++;
    case 1:
        fn_800E36CC(entity);
        fn_800FE808(entity, 2.0f * (step * 4.0f), entity->transform.rotation.y);
        if (fn_80013800(entity, 0) == 0 &&
            (distance <= entity->scale80 * 120.00001f || entity->value1042 != 0)) {
            if (mode != 0) {
                fn_800FE8D8(entity, 1, 1, 3, 0);
            } else {
                fn_800FE8D8(entity, 1, 1, 1, 0);
            }
        }
        break;
    }
}
