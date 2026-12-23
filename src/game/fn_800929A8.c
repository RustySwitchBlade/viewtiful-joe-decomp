#include "game.h"
typedef f32 Mtx34[3][4];
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void PSMTXMultVec(Mtx34 m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void fn_800EA618(void *a, int b, int c);
void fn_8009348C(GameEntity *e);
void fn_800FE808(GameEntity *e, f32 a, f32 b);
void fn_800FE8C0(GameEntity *e, int a, int b);

void fn_800929A8(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    switch (e->state92) {
    case 0: {
        GameEntity *owner = *(GameEntity **)((u8 *)e + 0x250);
        if (owner != 0) {
            Mtx34 m;
            e->flags7A8 |= 1;
            {
                u32 flags = e->flags8C;
                flags |= 0x8000;
                flags |= 0x40000;
                e->flags8C = flags;
            }
            e->group794 = owner->group794;
            e->transform.rotation.y = owner->transform.rotation.y;
            fn_800F89C4(m, owner->transform.rotation);
            PSMTXMultVec(m, &e->transform.position, &e->transform.position);
            PSVECAdd(&e->transform.position, &owner->transform.position, &e->transform.position);
            e->flags8C |= 0x1000;
            *(f32 *)((u8 *)e + 0x25C) = owner->transform.position.x;
            *(f32 *)((u8 *)e + 0x260) = owner->transform.position.y;
            *(f32 *)((u8 *)e + 0x264) = owner->transform.position.z;
            fn_800EA618((u8 *)e + 0x250, 0, 0);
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
        e->state7E7 = 2;
        e->value7EC = 13.200001f;
        e->speed7F0 = 9.52f;
        e->flags7E8 = 0x80000100;
        *((u8 *)e + 0x2C0) = 0;
        e->state92++;
    }
    case 1:
        if (e->value7EC > 0.0f) {
            e->value7EC = dt * 1.4f + e->value7EC;
        } else {
            e->flags7A8 &= ~0x10;
        }
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        if (e->transform.position.y <= e->referenceY - (*(f32 *)((u8 *)e + 0x58C) - *(f32 *)((u8 *)e + 0x5A4))) {
            u8 state = e->state7E7;
            if (state == 0 && e->value7EC <= 0.0f) {
                e->flags7A8 &= ~0x10;
                e->state93 = state;
                e->state92++;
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
