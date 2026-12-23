#include "game.h"

int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *entity);
void fn_80018CF0(GameEntity *entity, int modeA, int modeB);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* Runs a six-step action of an entity; state92 is the current step and flag7D5 counts the repeats of step 3. */
void fn_8007FE48(GameEntity *e) {
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x6E, 0, 0, 4);
        if (e->transform.rotation.y < 1.5707964f) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        if (e->flag7D5 == 0) {
            e->flag7D5 = 5;
        }
        e->flag7D0 = 0;
        e->state92++;
    case 1:
        if (fn_800E36CC(e)) {
            e->state92++;
        }
        if (e->valueF4 >= 2.0f) {
            e->flags17C |= 0x800000;
            e->flags17C &= ~0x03000000;
            e->flags17C &= ~0x400000;
            e->flags17C |= 0x8000;
            e->flags17C &= ~0x4000;
        }
        break;
    case 2:
        fn_800E348C(e, 0x6F, 0, 1, 4);
        e->flags17C |= 0x800000;
        e->flags17C &= ~0x03000000;
        e->flags17C &= ~0x400000;
        e->flags17C |= 0x8000;
        e->flags17C &= ~0x4000;
        fn_80129E1C(e, 0x28, 0);
        e->index9C = 0;
        e->flag7D5--;
        e->state92++;
    case 3:
        if (fn_800E36CC(e)) {
            fn_80129E1C(e, 0x28, 0);
            if (e->flag7D5 == 0) {
                e->state92++;
            } else {
                e->flag7D5--;
            }
        }
        break;
    case 4:
        fn_800E348C(e, 0x70, 0, 0, 4);
        if (e->state94 == 0x14) {
            fn_80018CF0(e, 0, 0);
            e->flags17C &= ~0xC000;
        } else {
            fn_80018CF0(e, 2, 2);
            e->flags17C |= 0xC000;
        }
        e->value7D8 = 0;
        e->state92++;
    case 5:
        if (fn_800E36CC(e)) {
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
}
