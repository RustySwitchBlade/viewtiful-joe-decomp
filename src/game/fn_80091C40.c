#include "game.h"
typedef f32 Mtx34[3][4];
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void PSMTXMultVec(Mtx34 m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void fn_800EA618(void *a, int b, int c);
void fn_8009348C(GameEntity *e);
void fn_800FE808(GameEntity *e, f32 a, f32 b);
void fn_800FE8C0(GameEntity *e, int a, int b);
extern void (*lbl_8021C12C[])(GameEntity *);

/* Lowers the y speed and moves y, stops it at the lower limit, runs the state91 handler, then raises three values to
   their limits. */
void fn_80091C40(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    f32 step;
    f32 floorY;
    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        e->value7EC -= 2.0f * dt;
        if (e->value7EC < -22.0f) {
            e->value7EC = -22.0f;
        }
        e->transform.position.y += e->value7EC * dt;
    }
    floorY = e->referenceY - (*(f32 *)((u8 *)e + 0x58C) - *(f32 *)((u8 *)e + 0x5A4));
    if (e->transform.position.y < floorY) {
        e->value260 = floorY;
        e->transform.position.y = floorY;
        e->flags7E8 = 0;
        e->value7EC = 0.0f;
        e->speed7F0 = 0.0f;
        e->state7E7 = 0;
    }
    lbl_8021C12C[e->state91](e);
    step = dt * 0.03f;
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
}

/* State handler: takes its placement from the linked entity at 0x250, sets a y angle of 0 or pi, then moves along it.
   Each time y is at the lower limit it starts again with smaller speeds; state93 counts the repeats. */
void fn_80091D80(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    switch (e->state92) {
    case 0: {
        GameEntity *owner = (GameEntity *)e->unk250;
        if (owner != 0) {
            Mtx34 m;
            e->flags7A8 |= 1;
            e->flags8C |= 0x8000;
            e->flags8C |= 0x40000;
            e->group794 = owner->group794;
            e->transform.rotation.y = owner->transform.rotation.y;
            fn_800F89C4(m, owner->transform.rotation);
            PSMTXMultVec(m, &e->transform.position, &e->transform.position);
            PSVECAdd(&e->transform.position, &owner->transform.position, &e->transform.position);
            e->flags8C |= 0x1000;
            e->value25C = owner->transform.position.x;
            e->value260 = owner->transform.position.y;
            e->value264 = owner->transform.position.z;
            fn_800EA618(&e->unk250, 0, 0);
            e->limit2E0 = owner->limit2E0;
            e->referenceY = owner->referenceY;
        }
        if ((e->flags7A8 & 0x200) && e->flag7D0 == 0) {
            fn_8009348C(e);
        }
        e->state830 = 0;
        e->flags7A8 |= 0x10;
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 3.1415927f;
        } else {
            e->transform.rotation.y = 0.0f;
        }
        if (!(lbl_803381B0->flagsAA4 & 0x08000000) && e->toggle7D2 == 0) {
            e->state7E7 = 2;
            e->value7EC = 9.6f;
            e->speed7F0 = 4.48f;
            e->flags7E8 = 0x80000100;
        }
        e->state2C0 = 0;
        e->state92++;
    }
    case 1:
        if (e->value7EC > 0.0f) {
            e->value7EC = dt * 1.4f + e->value7EC;
        } else {
            e->flags7A8 &= ~0x10;
        }
        if (!(lbl_803381B0->flagsAA4 & 0x08000000) && e->toggle7D2 == 0) {
            fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        }
        if (e->transform.position.y <= e->referenceY - (*(f32 *)((u8 *)e + 0x58C) - *(f32 *)((u8 *)e + 0x5A4))) {
            if (e->state7E7 == 0 && e->value7EC <= 0.0f) {
                e->flags7A8 &= ~0x10;
                if (e->toggle7D2 == 0 && !(lbl_803381B0->flagsAA4 & 0x08000000)) {
                    e->state93 = 0;
                    e->state92++;
                } else {
                    fn_800FE8C0(e, 1, 0);
                }
            }
        }
        break;
    case 2:
        e->state7E7 = 1;
        e->value7EC = 12.0f - (f32)(e->state93 * 2);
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
        if (e->transform.position.y <= e->referenceY - (*(f32 *)((u8 *)e + 0x58C) - *(f32 *)((u8 *)e + 0x5A4))) {
            if (e->state7E7 == 0 && e->value7EC <= 0.0f) {
                e->state93++;
                if (e->state93 <= 4) {
                    e->state92 = 2;
                } else {
                    fn_800FE8C0(e, 1, 0);
                }
            }
        }
        break;
    }
}
