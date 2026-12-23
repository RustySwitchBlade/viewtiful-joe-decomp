#include "game.h"
#include "game_entity.h"

f32 fn_8019D6A4(void);
int fn_8002DCF4(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_80028EC4(GameEntity* entity);

/*
 * Runs one step (flags9B6) of the sequence selected by mode9B4 and moves on to the next step, except that a step
 * whose call of fn_80028EC4 returns 0 is kept; the last step of a sequence always sets flags9B6 back to 0. Returns 1
 * only when the entity is below y = 0, which skips the sequence.
 */
int fn_80028AD4(GameEntity* entity) {
    f32 roll = fn_8019D6A4();

    entity->countFB4 = 0;
    fn_8002DCF4(&lbl_802C6280);
    fn_8002DCF4(entity);
    if (entity->transform.position.y < 0.0f) {
        fn_800FE8C0(entity, 1, 1);
        return 1;
    }
    switch (entity->mode9B4) {
    case 0:
        switch (entity->flags9B6) {
        case 0:
        case 4:
            if (fn_80028EC4(entity) != 0) {
                entity->flags9B6++;
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
            return 0;
        case 1:
            if (entity->link106C == NULL) {
                fn_800FE8C0(entity, 1, 2);
                entity->flags9B6++;
            } else {
                fn_800FE8C0(entity, 1, 1);
                entity->flags9B6++;
            }
            return 0;
        case 3:
        case 7:
            fn_800FE8C0(entity, 1, 0xF);
            entity->flags9B6++;
            return 0;
        case 2:
        case 5:
        case 6:
            if (roll >= 0.0f && roll < 0.75f) {
                fn_800FE8C0(entity, 1, 0x17);
            } else {
                fn_800FE8C0(entity, 1, 0xF);
            }
            entity->flags9B6++;
            return 0;
        case 8:
        default:
            if (fn_80028EC4(entity) != 0) {
                entity->flags9B6++;
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
            entity->flags9B6 = 0;
            return 0;
        }
        break;
    case 1:
        switch (entity->flags9B6) {
        case 0:
        case 4:
            if (fn_80028EC4(entity) != 0) {
                entity->flags9B6++;
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
            return 0;
        case 1:
            if (entity->link106C == NULL) {
                fn_800FE8C0(entity, 1, 3);
                entity->flags9B6++;
            } else {
                fn_800FE8C0(entity, 1, 1);
                entity->flags9B6++;
            }
            return 0;
        case 3:
        case 5:
            fn_800FE8C0(entity, 1, 0xF);
            entity->flags9B6++;
            return 0;
        case 2:
        case 6:
            if (roll >= 0.0f && roll < 0.75f) {
                fn_800FE8C0(entity, 1, 0x17);
            } else {
                fn_800FE8C0(entity, 1, 0xF);
            }
            entity->flags9B6++;
            return 0;
        case 7:
        default:
            if (fn_80028EC4(entity) != 0) {
                entity->flags9B6++;
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
            entity->flags9B6 = 0;
            return 0;
        }
        break;
    case 2:
        switch (entity->flags9B6) {
        case 0:
            if (fn_80028EC4(entity) != 0) {
                entity->flags9B6++;
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
            return 0;
        case 1:
            fn_800FE8C0(entity, 1, 0xF);
            entity->flags9B6++;
            return 0;
        case 2:
            if (roll >= 0.0f && roll < 0.75f) {
                fn_800FE8C0(entity, 1, 0x17);
            } else {
                fn_800FE8C0(entity, 1, 0xF);
            }
            entity->flags9B6++;
            return 0;
        case 3:
            if (entity->link106C == NULL) {
                fn_800FE8C0(entity, 1, 2);
                entity->flags9B6++;
            } else {
                if (roll >= 0.0f && roll < 0.5f) {
                    fn_800FE8C0(entity, 1, 0);
                } else {
                    fn_800FE8C0(entity, 1, 1);
                }
                entity->flags9B6++;
            }
            return 0;
        case 4:
            if (fn_80028EC4(entity) != 0) {
                entity->flags9B6++;
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
            return 0;
        case 5:
            if (fn_80028EC4(entity) != 0) {
                entity->flags9B6++;
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
            return 0;
        case 6:
        default:
            fn_800FE8C0(entity, 1, 0xF);
            entity->flags9B6 = 0;
            return 0;
        }
        break;
    }
    return 0;
}
