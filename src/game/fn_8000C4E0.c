#include "game.h"

typedef void (*EntityStateFn)(GameEntity *);
extern EntityStateFn lbl_80214040[];
extern u8 lbl_80214120[];
extern u8 lbl_80214158[];
extern u8 lbl_80214190[];
extern u8 lbl_802141C8[];
extern u8 lbl_80214200[];
extern u8 lbl_80214238[];
extern u8 lbl_80214270[];
extern u8 lbl_802142A8[];
extern u8 lbl_80214698[];
extern u8 lbl_802146D0[];
extern u8 lbl_80214708[];
extern u8 lbl_80214740[];
extern u8 lbl_80214778[];
extern u8 lbl_802147B0[];
void fn_800A28EC(GameEntity *, int);
int fn_800C3358(void *, int);
void fn_8019CAC0(void *);
void fn_800A402C(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800DD4C4(GameEntity *);
void fn_800A0A24(GameEntity *, int);

/* Per-frame update of an entity: vertical speed, clamps to limit2E0 and referenceY, the handler for
   its kind90, then the release of its three objects or its fn_800DD9A0 tables, chosen by state94. */
void fn_8000C4E0(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;

    e->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        if (e->transform.position.y > e->limit2E0) {
            e->transform.position.y = e->limit2E0;
            e->value260 = e->limit2E0;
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
        if (!(e->kind90 == 1 && e->state91 == 0x20) && !(e->kind90 == 1 && e->state91 == 0x15) &&
            !(e->kind90 == 1 && e->state91 == 4)) {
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
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_80214040[e->kind90](e);
        } else {
            e->state830 = 0;
        }
        if (e->flags7A8 & 1) {
            e->transform.position.x = 0.0f;
        }
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    if (e->flags7A8 & 0x80000000) {
        if (e->objectFE0 != NULL) {
            if (fn_800C3358(e->objectFE0, 0x123)) {
                fn_8019CAC0(e->objectFE0);
            }
            e->objectFE0 = NULL;
        }
        if (e->objectFE4 != NULL) {
            if (fn_800C3358(e->objectFE4, 0x297)) {
                fn_8019CAC0(e->objectFE4);
            }
            e->objectFE4 = NULL;
        }
        if (e->objectFE8 != NULL) {
            if (fn_800C3358(e->objectFE8, 0x297)) {
                fn_8019CAC0(e->objectFE8);
            }
            e->objectFE8 = NULL;
        }
        fn_800A402C(e);
        return;
    }
    if (e->state94 == 0x14 || e->state94 == 0x4C) {
        fn_800DD9A0(e, lbl_80214158);
    } else {
        fn_800DD9A0(e, lbl_80214120);
    }
    if (!(e->flags7A8 & 0x10)) {
        if (e->state94 == 8 || e->state94 == 0x81 || e->state94 == 0x14 || e->state94 == 0x4C) {
            fn_800DD9A0(e, lbl_80214698);
        } else {
            fn_800DD9A0(e, lbl_80214190);
        }
        if (e->state94 == 0x14 || e->state94 == 0x4C) {
            fn_800DD9A0(e, lbl_802146D0);
            fn_800DD9A0(e, lbl_80214708);
            fn_800DD9A0(e, lbl_80214740);
            fn_800DD9A0(e, lbl_80214778);
            fn_800DD9A0(e, lbl_802147B0);
        } else {
            fn_800DD9A0(e, lbl_802141C8);
            fn_800DD9A0(e, lbl_80214200);
            fn_800DD9A0(e, lbl_80214238);
            fn_800DD9A0(e, lbl_80214270);
            fn_800DD9A0(e, lbl_802142A8);
        }
    }
    fn_800DD4C4(e);
    fn_800A0A24(e, 2);
}
