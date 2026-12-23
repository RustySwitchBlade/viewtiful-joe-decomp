#include "game.h"

#define PI 3.1415927f

void fn_80056378(GameEntity *);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800FE8C0(void *, s8, s8);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

/* As fn_800557E0, but the entity only moves up and down: speed7F0 is 0 and fn_800FE808 is not called */
void fn_80055C5C(GameEntity *e) {
    GameVec3 offset;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_80056378(e);
        }
        fn_800E348C(e, 4, 0, 5, 2);
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->state7E7 = 2;
        e->value7EC = 24.0f;
        e->speed7F0 = 0.0f;
        e->flags7E8 = 0x80000100;
        e->state2C0 = 0;
        e->state92++;
        /* fallthrough */
    case 1:
        fn_800E36CC(e);
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        e->value7EC -= step * 1.8f;
        e->transform.position.y += e->value7EC * step;
        if (e->state2C0 != 0 || (e->flags174 & 0x20) ||
            (e->transform.position.y <= e->referenceY && e->state7E7 == 0)) {
            fn_800FE8C0(e, 3, 0);
        } else {
            offset.x = 0.0f;
            offset.y = -10.0f;
            offset.z = 20.0f;
            fn_800FE970(player, e, 0, &offset, 45.0f, 0, 10);
        }
        break;
    }
}
