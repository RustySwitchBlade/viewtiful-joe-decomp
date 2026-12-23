#include "game.h"
#include "game_entity.h"

void fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800E36CC(void* object);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);

void fn_80014DD0(GameEntity* entity, f32 distance) {
    f32 step = lbl_803381B0->value52484;
    int direction = (entity->flags98 & 3) << 2;

    switch (entity->state93) {
    case 0:
        if (entity->state94 == 8 || entity->state94 == 0x81) {
            fn_800E348C(entity, 0x49, direction, 5, 6);
        } else {
            fn_800E348C(entity, 6, direction, 5, 6);
        }
        entity->valueA4 = 15.0f;
        entity->state93++;
        /* fall through */
    case 1:
        fn_800E36CC(entity);
        if ((entity->valueA4 -= step) < 0.0f || distance > 450.0f) {
            fn_800FE8D8(entity, 1, 1, 1, 0);
        }
        fn_800FE808(entity, -(step * 4.0f), entity->transform.rotation.y);
        break;
    }
}
