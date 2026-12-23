#include "game.h"
s32 fn_800FE8C0(GameEntity *e, int a, int b);
f32 sinf(f32 x);
void fn_8008D478(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    switch (e->state92) {
    case 0:
        if (e->target820.z > e->transform.position.z) {
            e->value7B4 = -16.0f;
            e->state92 = 2;
        } else {
            e->value7B4 = 16.0f;
            e->state92 = 1;
        }
        break;
    case 1:
        e->transform.position.z += e->value7B4;
        if (e->flags174 & 0x40) {
            e->value7B4 -= dt * 0.5f;
        } else {
            e->value7B4 -= dt;
        }
        if (e->value7B4 <= 0.0f) {
            e->value7B4 = 0.0f;
            if (e->transform.position.y <= e->referenceY + 35.0f) {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    case 2:
        e->transform.position.z += e->value7B4;
        if (e->flags174 & 0x40) {
            e->value7B4 += dt * 0.5f;
        } else {
            e->value7B4 += dt;
        }
        if (e->value7B4 >= 0.0f) {
            e->value7B4 = 0.0f;
            if (e->transform.position.y <= e->referenceY + 35.0f) {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    }
    if (e->flags174 & 0x40) {
        e->value7EC = dt * 0.45f;
        e->value7AC += 0.04f;
        while (e->value7AC >= 3.1415927f) {
            e->value7AC -= 6.2831855f;
        }
        while (e->value7AC <= -3.1415927f) {
            e->value7AC += 6.2831855f;
        }
        e->transform.position.y += sinf(e->value7AC) * 0.2f * dt;
        e->transform.position.z += sinf(e->value7AC) * 0.5f * dt;
    }
}
