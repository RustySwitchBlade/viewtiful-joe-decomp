#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);

/*
 * Unless flagsA80 bit 0x2000 is set, lowers value7EC and moves the entity's y by it. Either way, stops the entity at
 * referenceY (not while flags7A8 bit 0x40 is set and the top byte of flags2FC is 0x7F). Then runs state92: 0 turns the
 * entity to the nearer of 0 and pi and sets a speed of 6.3, 1 waits for the speed to drop, 2 waits until the entity is
 * back at referenceY and calls fn_800FE8C0.
 */
void fn_800B6ECC(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        if ((e->value7EC -= step * 1.8f) < -22.0f) {
            e->value7EC = -22.0f;
        }
        e->transform.position.y += e->value7EC * step;
    }
    if (e->transform.position.y < e->referenceY &&
        (!(e->flags7A8 & 0x40) || (e->flags2FC & 0xFF000000) != 0x7F000000)) {
        e->value260 = e->referenceY;
        e->transform.position.y = e->referenceY;
        e->flags7E8 = 0;
        e->value7EC = 0.0f;
        e->speed7F0 = 0.0f;
        e->state7E7 = 0;
    }
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 3, 0, 0x80000000, 4);
        e->flags7A8 |= 0x40;
        e->state7E7 = 1;
        if (e->transform.rotation.y < 1.5707964f) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->value7EC = 6.2999997f;
        e->speed7F0 = 0.0f;
        e->flags7E8 = 0x80000000;
        if (e->transform.rotation.y <= 1.5707964f) {
            e->flags7E8 |= 0x02000000;
        } else {
            e->flags7E8 |= 0x01000000;
        }
        e->state92++;
        break;
    case 1:
        if (e->value7EC <= step * 5.0f) {
            fn_800E348C(e, 4, 0, 0, 2);
            e->state92 = 2;
        }
        /* fall through */
    case 2:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            fn_800FE8C0(e, 3, 0);
            break;
        }
        {
            f32 v = e->value7EC;
            e->value7EC = v + step * (v > 0.0f ? 1.4f : 0.7f);
        }
        break;
    }
}
