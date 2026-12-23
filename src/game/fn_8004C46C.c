#include "game.h"
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 c, f32 d);
int fn_800E348C(GameEntity *e, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *e);
int fn_8004B3F0(GameEntity *e, int a);
void fn_800FE8D8(GameEntity *e, int a, int b, int c, int d);
void fn_800FE808(GameEntity *e, f32 a, f32 b);
void fn_8004C46C(GameEntity *e, f32 dist, int flag) {
    f32 dt = lbl_803381B0->value52484;
    int shift = (e->flags98 & 3) << 2;
    GameEntity *player = &lbl_802C6280;
    e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position, e->transform.rotation.y, dt * 0.10471976f);
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }
    switch (e->state93) {
    case 0:
        fn_800E348C(e, 2, shift, 5, 6);
        e->state93++;
    case 1:
        fn_800E36CC(e);
        if (fn_8004B3F0(e, 0) != 0) {
            break;
        }
        if (dist <= 170.0f || e->value1042 != 0) {
            if (flag != 0) {
                fn_800FE8D8(e, 1, 1, 3, 0);
            } else {
                fn_800FE8D8(e, 1, 1, 1, 0);
            }
        }
        fn_800FE808(e, dt * 8.0f, e->transform.rotation.y);
        break;
    }
}
