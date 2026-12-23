#include "game.h"

int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
void fn_800E36CC(GameEntity *entity);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);

void fn_8007D898(GameEntity *e, f32 distance) {
    f32 step = lbl_803381B0->value52484;
    s32 dir = (e->flags98 & 3) * 4;

    switch (e->state93) {
    case 0:
        fn_800E348C(e, 6, dir, 5, 6);
        e->valueA4 = 15.0f;
        e->state93++;
    case 1:
        fn_800E36CC(e);
        e->valueA4 -= step;
        if (e->valueA4 < 0.0f || distance > 450.0f) {
            fn_800FE8D8(e, 1, 1, 1, 0);
        }
        fn_800FE808(e, -(step * 4.0f), e->transform.rotation.y);
        break;
    }
}
