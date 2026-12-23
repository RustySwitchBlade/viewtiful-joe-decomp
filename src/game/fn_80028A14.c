#include "game.h"
#include "game_entity.h"

int fn_8002DCF4(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

int fn_80028A14(GameEntity* entity) {
    if (lbl_803381B0->flagsA70 & 0x8000) {
        fn_800FE8C0(entity, 1, 0);
        return 1;
    }
    if (!(entity->transform.position.y < 0.0f)) {
        entity->flagsA24 &= ~1;
        if (entity->state91 != 0) {
            goto fail;
        }
        /* evaluated twice in the original */
        fn_8002DCF4(&lbl_802C6280);
        fn_8002DCF4(entity);
        if ((fn_8002DCF4(&lbl_802C6280) ^ fn_8002DCF4(entity)) != 2) {
            goto fail;
        }
    }
    fn_800FE8C0(entity, 1, 1);
    return 1;
fail:
    return 0;
}
