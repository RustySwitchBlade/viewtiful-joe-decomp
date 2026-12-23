#include "game.h"
#include "game_entity.h"

f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
int fn_800E95A8(const GameTransform *, const GameTransform *);
f32 fn_800E9F74(f32 value, int mode);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800FE8D8(GameEntity *, int, int, int, int);
int fn_8004B3F0(GameEntity *, int);
int fn_8004C80C(GameEntity *);
void fn_8004C82C(GameEntity *);

/* State handler, stepped by state93: picks the next state from the distance passed in, or turns to one side in 2 and 3. */
void fn_8004BE84(GameEntity *e, f32 distance, int mode) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    int sub = (e->flags98 & 3) * 4;
    f32 level;
    f32 step;

    switch (e->state93) {
    case 0:
        fn_800E348C(e, 0, sub, 1, 4);
        e->count7D4 = 0;
        e->state93++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            if (++e->count7D4 > 2) {
                fn_800FE8C0(e, 1, 1);
            }
        }
        if (fn_800E95A8(&e->transform, &player->transform) == 0) {
            e->state93 = 2;
            break;
        }
        if ((e->state1041 == 1 && e->value1042 == 0) || ((e->flags174 & 0x20) && e->value1042 == 0)) {
            fn_8004C82C(e);
            break;
        }
        level = (int)e->value1042 * 110.0f + 340.0f;
        if (distance > level + 140.0f) {
            if ((e->valueA4 = fn_800E9F74(e->valueA4 - dt, 2)) <= 0.0f) {
                fn_800FE8D8(e, 1, 1, 0, 0);
            }
        } else if (distance > level + 40.0f) {
            if ((e->valueA4 = fn_800E9F74(e->valueA4 - dt, 2)) <= 0.0f) {
                fn_800FE8C0(e, 1, 5);
            }
        } else if (fn_8004C80C(e) != 0 && distance < (int)e->value1042 * 170.0f + 170.0f - 30.000002f) {
            fn_800FE8D8(e, 1, 1, 2, 0);
        } else if (e->value7C8 <= 0.0f) {
            if (distance <= 170.0f) {
                e->value7C8 = 10.0f;
                if (mode != 0) {
                    fn_8004C82C(e);
                } else if (fn_8004B3F0(e, 0) == 0) {
                    fn_800FE8D8(e, 1, 1, 2, 0);
                }
            } else if (e->value1042 != 0) {
                e->valueA4 = (e->flags98 & 0x1F) * 20;
                e->valueA4 += 40.0f;
                fn_800FE8D8(e, 1, 0, 1, 0);
            } else {
                fn_800FE8D8(e, 1, 1, 1, 0);
            }
        }
        break;
    case 2:
        fn_800E348C(e, 1, 0, 5, 1);
        if (player->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = 3.1415927f;
        }
        e->state93++;
    case 3:
        fn_800E36CC(e);
        step = fn_800E93E8(e->transform.rotation.y, e->angle2EC, dt * 0.10471976f);
        e->transform.rotation.y += step;
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (step == 0.0f) {
            e->state93 = 0;
        }
        break;
    }
}
