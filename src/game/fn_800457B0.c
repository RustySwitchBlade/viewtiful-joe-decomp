#include "game.h"

void fn_800A28EC(GameEntity *, int);
void fn_800A402C(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800DD4C4(GameEntity *);
void fn_800A0A24(GameEntity *, int);

typedef void (*EntityHandler)(GameEntity *);

/* One handler per kind90. */
extern EntityHandler lbl_80216CC8[];
extern u8 lbl_80216D3C[];
extern u8 lbl_80216D74[];
extern u8 lbl_80216DAC[];
extern u8 lbl_80216DE4[];
extern u8 lbl_80216E1C[];
extern u8 lbl_80216E54[];
extern u8 lbl_80216E8C[];

/* Moves an entity in y by value7EC within its limits, runs its kind90 handler, then the calls on its tables. */
void fn_800457B0(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    e->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        if (e->transform.position.y > e->limit2E0) {
            e->value260 = e->limit2E0;
            e->transform.position.y = e->limit2E0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            e->value7EC -= step * 1.8f;
            if (e->flags174 & 0x400) {
                e->value7EC -= step * (1.8f * 0.2f);
            }
            if (e->flags174 & 0x200) {
                e->value7EC += step * (1.8f * 0.1f);
                if (e->value7EC < -4.4f) {
                    e->value7EC = -4.4f;
                }
            } else if (e->value7EC < -22.0f) {
                e->value7EC = -22.0f;
            }
            e->transform.position.y += e->value7EC * step;
        }
        if (!(e->kind90 == 1 && e->state91 == 0xB)) {
            e->flags7A8 &= ~0x40;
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
        e->flags8C |= 0x800;
        if (e->kind90 == 1 && e->state91 == 7) {
            e->flags178 &= ~0x200;
        } else {
            e->flags178 |= 0x200;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_80216CC8[e->kind90](e);
        } else {
            e->state830 = 0;
        }
        if (e->flags7A8 & 1) {
            e->transform.position.x = 0.0f;
        }
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    if ((s32)e->flags7A8 < 0) {
        fn_800A402C(e);
        return;
    }
    if (!(e->flags7A8 & 0x10)) {
        fn_800DD9A0(e, lbl_80216D3C);
        fn_800DD9A0(e, lbl_80216D74);
        fn_800DD9A0(e, lbl_80216DAC);
        fn_800DD9A0(e, lbl_80216DE4);
        fn_800DD9A0(e, lbl_80216E1C);
        fn_800DD9A0(e, lbl_80216E54);
        fn_800DD9A0(e, lbl_80216E8C);
    }
    fn_800DD4C4(e);
    fn_800A0A24(e, 2);
}
