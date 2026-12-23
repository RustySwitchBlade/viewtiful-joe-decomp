#include "game.h"
#include "game_entity.h"

s32 fn_800FE8C0(GameEntity *, s32, s32);

void fn_8009E59C(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    switch (e->state92) {
    case 0:
        e->value9E4 = e->transform.position.x / e->value9E8;
        e->flags7A8 |= 1;
        e->state92++;
        break;
    case 1:
        e->transform.position.x -= e->value9E4 * dt;
        e->value7EC += dt;
        e->value9E8 -= dt;
        if (e->value9E8 < 0.0f) {
            e->state92++;
        }
        break;
    case 2:
        e->flags7A8 &= ~1;
        fn_800FE8C0(e, 1, 0);
        break;
    }
}
