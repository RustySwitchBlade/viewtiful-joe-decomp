#include "game.h"

f32 sinf(f32);

void fn_800FE8C0(GameEntity *, s32, s32);

/* state92 0 sets state7E7, value7EC, speed7F0 and flags7E8. state92 1 calls fn_800FE8C0 once position.y is no more
   than 35 above referenceY; until then, while bit 0x40 of flags174 is set, it raises value7EC, advances the angle in
   value7AC (wrapped into -pi to pi) and moves position.y and position.z by its sine. */
void fn_8008D2B8(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        e->state7E7 = 1;
        e->value7EC = 12.0f;
        e->speed7F0 = 5.6f;
        e->flags7E8 = 0x80000100;
        e->state92++;
        break;
    case 1:
        if (e->transform.position.y <= e->referenceY + 35.0f) {
            fn_800FE8C0(e, 1, 0);
        } else if (e->flags174 & 0x40) {
            if (e->value7EC > 0.0f) {
                e->value7EC += dt * 1.8f;
            } else {
                e->value7EC += dt * 0.9f;
            }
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
        break;
    }
}
