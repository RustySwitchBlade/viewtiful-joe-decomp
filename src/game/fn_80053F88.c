#include "game.h"

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
int fn_80129E1C(GameEntity *, int, int);
void fn_800FE8C0(GameEntity *, s32, s32);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
f32 cosf(f32);

/* Steps by state92: 0 picks random y and z steps (angle7B0 and value7B4) and sets value7C8 and valueA4; 1 moves by
   those steps, adds a cosine of value7C8 to y, and brings each step toward zero by the frame step, down to 2 (a positive
   z step that gets below 2 goes back to 20). When valueA4 has run down, it calls fn_800FE8C0. */
void fn_80053F88(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 1, e->flags98 & 0xF, 5, 0);
        e->state830 = 0;
        e->flags7A8 |= 0x10;
        e->angle7B0 = fn_8019D6A4() * 14.0f;
        if ((e->angle7B0 < 0.0f ? -e->angle7B0 : e->angle7B0) < 4.0f) {
            e->angle7B0 *= 4.0f;
        }
        e->value7B4 = fn_8019D704() * 10.0f;
        if ((e->value7B4 < 0.0f ? -e->value7B4 : e->value7B4) < 3.0f) {
            e->value7B4 *= 3.0f;
        }
        e->value7C8 = e->flags98 * 3 + 1.5707964f;
        e->valueA4 = 22.0f;
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            fn_80129E1C(e, 1, 0);
        }
        e->transform.position.y += e->angle7B0;
        e->transform.position.y += cosf(e->value7C8) * 8.0f * step;
        e->value7C8 += step * 0.2f;
        if (e->value7B4 > 20.0f) {
            e->value7B4 = 20.0f;
        }
        e->transform.position.z += e->value7B4;
        if (e->angle7B0 > 0.0f) {
            e->angle7B0 -= step;
            if (e->angle7B0 < 2.0f) {
                e->angle7B0 = 2.0f;
            }
        } else {
            e->angle7B0 += step;
            if (e->angle7B0 > -2.0f) {
                e->angle7B0 = -2.0f;
            }
        }
        if (e->value7B4 > 0.0f) {
            e->value7B4 -= step;
            if (e->value7B4 < 2.0f) {
                e->value7B4 = 20.0f;
            }
        } else {
            e->value7B4 += step;
            if (e->value7B4 > -2.0f) {
                e->value7B4 = -2.0f;
            }
        }
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f) {
            e->flags7A8 &= ~0x10;
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
}
