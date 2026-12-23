#include "game.h"
extern const f32 lbl_801FA0F4[];
extern const f32 lbl_801FA0F8[];
extern const f32 lbl_801FA0FC[];
extern const f32 lbl_801FA100[];
int fn_800E348C(GameEntity *e, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *e);
void fn_800FE8D8(GameEntity *e, int a, int b, int c, int d);
void fn_800FE808(GameEntity *e, f32 a, f32 b);
void fn_8004C62C(GameEntity *e, f32 dist) {
    f32 dt = lbl_803381B0->value52484;
    int shift = (e->flags98 & 3) << 2;
    switch (e->state93) {
    case 0:
        fn_800E348C(e, 2, shift, 5, 6);
        e->valueA4 = lbl_801FA0F4[0];
        e->state93++;
    case 1:
        fn_800E36CC(e);
        e->valueA4 -= dt;
        if (e->valueA4 < lbl_801FA0F8[0] || dist > lbl_801FA0FC[0]) {
            fn_800FE8D8(e, 1, 1, 1, 0);
        }
        fn_800FE808(e, -(dt * lbl_801FA100[0]), e->transform.rotation.y);
        break;
    }
}
