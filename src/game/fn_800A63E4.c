#include "game.h"
#include "game_entity.h"

void fn_8003B5FC(GameVec3 *, s32, s32, s32, s32, s32);
void fn_800A6764(GameEntity *);
void fn_800A764C(GameEntity *);
int fn_800B10A8(GameEntity *, int);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);
void fn_800FE8C0(GameEntity *, s32, s32);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

/* Advances valueA4 and runs one step of the five-state sequence in state92. */
void fn_800A63E4(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;

    if (e->objectFE0 != 0 && e->objectFE0->valueB4 > 80.0f) {
        e->objectFE0->valueB4 = 80.0f;
        e->objectFE0->valueC4 = 1.0f;
    }
    e->valueA4 += dt;
    switch (e->state92) {
    case 0:
        e->valueA4 = 0.0f - fn_8019D6A4() * 10.0f;
        e->state92++;
        /* fallthrough */
    case 1: {
        GameEntity *link = e->link1070;
        if (link->mode9B4 & 8) {
            GameVec3 v;
            e->mode9B4 |= 1;
            link->count9BC++;
            fn_800A764C(e);
            v = e->vector19C;
            v.y += 40.0f;
            fn_8003B5FC(&v, 4, 0x28, 0x3C, 0x28, 0x34D);
            e->valueA4 = -(fn_8019D6A4() * 60.0f);
            e->timerB0 = 1.0f;
            e->index9C4 = e->valueFAC;
            e->state92++;
        } else if (e->valueA4 > 300.0f) {
            fn_800FE8C0(e, 1, 2);
        }
        break;
    }
    case 2:
        e->index9C4 = e->valueFAC;
        fn_800A6764(e);
        if (e->valueA4 > 30.0f) {
            fn_800B10A8(e, 6);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        if (e->state95 == 0) {
            e->transform.position.z -= dt * 4.0f + fn_8019D704() * 0.5f;
        } else {
            e->transform.position.z += dt * 4.0f + fn_8019D704() * 0.5f;
        }
        if (e->valueA4 > 420.0f || e->index9C4 > e->valueFAC) {
            e->mode9B4 &= ~4;
            if (e->objectFE0 != 0) {
                e->objectFE0->valueC4 = 0.2f;
                e->objectFE0 = 0;
            }
            if (e->index9C4 > e->valueFAC) {
                e->state95 = !e->state95;
            }
            e->valueA4 = 0.0f;
            e->index9C4 = e->valueFAC;
            e->state92++;
        }
        break;
    case 4:
        e->index9C4 = e->valueFAC;
        if (e->valueA4 > 300.0f) {
            fn_800A764C(e);
            e->valueA4 = 0.0f;
            e->state92 -= 2;
        }
        break;
    }
    if (!(e->flags174 & 0x20)) {
        GameVec3 delta;
        delta.x = e->transform.position.x - e->value25C;
        delta.y = e->transform.position.y - e->value260;
        delta.z = e->transform.position.z - e->value264;
        fn_800E9730(*(s32 *)((u8 *)e + 0x304), &delta, 1, 0);
    }
}
