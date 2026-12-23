/* State function of an entity linked to another one (unk250). State 0 raises the three scale values to 1
   and turns rotation.z; state 1 lowers the scales to 0.06. The link's byte at 0x9A (pad9A[0]) moves it
   on: 0 starts state 1, 9 goes back to state 0. Without a link, or when the link's kind90 is 3, it sets
   the top flags7A8 bit. */
#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f
#define TAU 6.2831855f

#define WRAP(a)                 \
    while ((a) >= PI) {         \
        (a) -= TAU;             \
    }                           \
    while ((a) <= -PI) {        \
        (a) += TAU;             \
    }

#define GAME lbl_803381B0

int fn_80129E1C(GameEntity *, int, int);

void fn_800519CC(GameEntity *e) {
    GameEntity *link = (GameEntity *)e->unk250;
    f32 step = GAME->value52484;

    if (link != 0) {
        switch (e->state92) {
        case 0:
            if (e->value78 < 1.0f) {
                e->value78 += step * 0.08f;
            } else {
                e->value78 = 1.0f;
            }
            if (e->value7C < 1.0f) {
                e->value7C += step * 0.08f;
            } else {
                e->value7C = 1.0f;
            }
            if (e->scale80 < 1.0f) {
                e->scale80 += step * 0.08f;
            } else {
                e->scale80 = 1.0f;
            }
            e->transform.rotation.z += step * (PI / 12);
            WRAP(e->transform.rotation.z)
            if (e->state94 == 0xE && link->pad9A[0] == 9) {
                if (link->kind90 == 1 && link->state91 == 0 && (GAME->flagsAA4 & 0x20000000)) {
                    fn_80129E1C(e, 1, 0);
                }
                if (link->kind90 == 1 && link->state91 == 1 && (GAME->flagsAA4 & 0x20000000)) {
                    fn_80129E1C(e, 1, 0);
                }
                e->valueA4 += step;
                if (GAME->flagsAA4 & 0x08000000) {
                    if (e->valueA4 >= 50.0f) {
                        if (!(GAME->flagsAA4 & 0x40000000)) {
                            fn_80129E1C(e, 2, 0);
                        }
                        e->valueA4 = 0.0f;
                    }
                } else {
                    if (e->valueA4 >= 78.0f) {
                        if (!(GAME->flagsAA4 & 0x40000000)) {
                            fn_80129E1C(e, 0, 0);
                        }
                        e->valueA4 = 0.0f;
                    }
                }
            }
            if (link->pad9A[0] == 0) {
                e->state92++;
            }
            break;
        case 1:
            if (e->value78 < 0.06f) {
                e->value78 = 0.06f;
                e->value7C = 0.06f;
                e->scale80 = 0.06f;
                e->flags8C &= ~4;
            } else {
                e->value78 -= step * 0.03f;
                e->value7C -= step * 0.03f;
                e->scale80 -= step * 0.03f;
            }
            if (link->pad9A[0] == 9) {
                e->state92 = 0;
                e->flags8C |= 4;
            }
            break;
        }
        if (link->kind90 != 3) {
            return;
        }
    }
    e->flags7A8 |= 0x80000000;
}
