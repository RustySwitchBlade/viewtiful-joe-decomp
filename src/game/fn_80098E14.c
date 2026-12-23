#include "game.h"

s32 fn_800A0740(GameEntity *entity, s32 value);
void fn_800DD9A0(GameEntity *entity, void *table);
void fn_800E9668(GameTransform *transform, const GameVec3 *offset);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *entity, int a, int b);
void fn_801A8D30(GameEntity *entity, f32 value);
extern void (*lbl_8021C814[])(GameEntity *);
extern u8 lbl_8021C854[];

/* Sets up flags and full scale, then enters the first state. */
void fn_80098E14(GameEntity *e) {
    e->value2E8 = 10000.0f;
    e->flags8C = (e->flags8C & 0xFFFF68FF) | 0x100000 | 0x10;
    fn_800DD9A0(e, lbl_8021C854);
    fn_801A8D30(e, 1.6f);
    fn_800A0740(e, 0);
    e->value7C4 = 1.0f;
    e->value78 = 1.0f;
    e->value7C8 = 1.0f;
    e->value7C = 1.0f;
    e->value7CC = 1.0f;
    e->scale80 = 1.0f;
    fn_800FE8C0(e, 1, 0);
}

void fn_80098EBC(GameEntity *e) {
    lbl_8021C814[e->state91](e);
}

void fn_80098EF4(void) {
}

/* Applies a falling speed down to the reference height, then steps through state92: launch,
 * scale up while moving, and five more launches (counted in state93), the first at the same
 * speeds and the rest slower, before going back to state91 0, whose handler is empty. */
void fn_80098EF8(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;

    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        e->value7EC -= dt * 1.8f;
        if (e->value7EC < -20.0f) {
            e->value7EC = -20.0f;
        }
        e->transform.position.y += e->value7EC * dt;
    }
    if (e->transform.position.y < e->referenceY + 0.0f) {
        e->value260 = e->referenceY + 0.0f;
        e->transform.position.y = e->referenceY + 0.0f;
        e->flags7E8 = 0;
        e->state7E7 = 0;
        e->value7EC = 0.0f;
        e->speed7F0 = 0.0f;
    }
    switch (e->state92) {
    case 0:
        e->state7E7 = 1;
        if (e->transform.rotation.y < 1.5707964f) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->value7EC = 10.0f;
        e->speed7F0 = 5.6f;
        e->flags7E8 = 0x80000100;
        if (e->transform.rotation.y <= 1.5707964f) {
            e->flags7E8 = 0x82000100;
        } else {
            e->flags7E8 = 0x81000100;
        }
        e->flags7A8 |= 1;
        e->flags8C |= 0x9000;
        fn_801A8D30(e, 1.0f);
        e->state92++;
    case 1: {
        f32 step = dt * 0.03f;

        e->value78 += step;
        if (e->value78 > e->value7C4) {
            e->value78 = e->value7C4;
        }
        e->value7C += step;
        if (e->value7C > e->value7C8) {
            e->value7C = e->value7C8;
        }
        e->scale80 += step;
        if (e->scale80 > e->value7CC) {
            e->scale80 = e->value7CC;
        }
        if (e->value7EC > 0.0f) {
            e->value7EC += dt * 1.4f;
        } else {
            e->value7EC += dt * 0.7f;
        }
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        fn_800E9668(&e->transform, &e->offset268);
        if (e->transform.position.x < 0.0f) {
            e->transform.position.x = 0.0f;
            e->flags7A8 &= ~0x10;
        }
        if (e->transform.position.y <= e->referenceY + 0.0f && e->state7E7 == 0) {
            e->flags7A8 |= 1;
            e->state93 = 0;
            e->state92++;
            e->flags7A8 &= ~0x10;
        }
        break;
    }
    case 2:
        e->state7E7 = 1;
        e->value7EC = 10.0f - (f32)(e->state93 * 2);
        if (e->value7EC < 0.0f) {
            e->value7EC = 1.0f;
        }
        e->speed7F0 = 5.6f - (f32)(e->state93 * 2);
        if (e->speed7F0 < 0.0f) {
            e->speed7F0 = 1.0f;
        }
        e->flags7E8 = 0x80000100;
        if (e->transform.rotation.y <= 1.5707964f) {
            e->flags7E8 = 0x82000100;
        } else {
            e->flags7E8 = 0x81000100;
        }
        e->state92++;
    case 3:
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        if (e->transform.position.y <= e->referenceY + 0.0f && e->state7E7 == 0) {
            e->state93++;
            if (e->state93 <= 4) {
                e->state92 = 2;
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    }
}
