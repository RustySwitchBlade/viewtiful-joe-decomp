#include "game.h"
#include "game_entity.h"

s32 fn_800FE8C0(GameEntity *, s32, s32);

void fn_800943C4(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    switch (e->state92) {
    case 0:
        *(GameVec3 *)&e->value7AC = e->transform.position;
        e->value7AC /= e->valueA8;
        e->flags7A8 |= 1;
        e->state92++;
        e->value7EC = e->valueA8 * 0.4f * 0.5f;
        break;
    case 1:
        e->transform.position.x -= e->value7AC * dt;
        e->valueA8 -= dt;
        if (e->valueA8 < 0.0f) {
            e->state92++;
        }
        break;
    case 2:
        e->flags7A8 &= ~1;
        fn_800FE8C0(e, 1, 0);
        break;
    }
}
