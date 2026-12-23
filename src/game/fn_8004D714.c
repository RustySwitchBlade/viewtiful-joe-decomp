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

typedef f32 Mtx[3][4];

typedef struct Joint {
    u8 pad0[0x90];
    f32 rotation[4];
} Joint;

typedef void (*EntityStateFn)(GameEntity *);
extern EntityStateFn lbl_80217118[];
extern u8 lbl_802171C4[];
extern u8 lbl_80217234[];
extern u8 lbl_8021726C[];
extern u8 lbl_802172A4[];
extern u8 lbl_802172DC[];
extern u8 lbl_80217314[];
extern u8 lbl_802176CC[];

void fn_800A28EC(GameEntity *, int);
void fn_800DD9A0(GameEntity *, const void *);
f32 fn_8019D6A4(void);
Joint *fn_8019D610(u32 id, s32 index);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void C_QUATMtx(f32 *quat, Mtx m);
void fn_8019C5C0(GameEntity *);
void fn_800DD4C4(GameEntity *);

static inline f32 ClampToZero(f32 value) {
    return value < 0.0f ? 0.0f : value;
}

/* Update: value7EC accumulates into the y position between limit2E0 and referenceY, then the
   per-kind handler runs. timer9D8 (0 to 1) sets valueB4 of the two linked objects, which are
   dropped once it reaches zero. Joints 4 and 5 turn about y by random steps, in opposite
   directions. */
void fn_8004D714(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameWorldObject *a;
    GameWorldObject *b;
    Joint *joint;
    Mtx m;

    e->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        if (!(e->flags7A8 & 0x20)) {
            if (e->transform.position.y > e->limit2E0) {
                e->transform.position.y = e->limit2E0;
                e->value260 = e->limit2E0;
            }
            if ((e->value7EC -= dt * 1.8f) < -22.0f) {
                e->value7EC = -22.0f;
            }
            e->transform.position.y += e->value7EC * dt;
            if (e->flags8C & 0x2000) {
                if (e->transform.position.y <= e->referenceY) {
                    e->value260 = e->referenceY;
                    e->flags7E8 = 0;
                    e->value7EC = 0.0f;
                    e->speed7F0 = 0.0f;
                    e->transform.position.y = e->referenceY;
                    e->state7E7 = 0;
                }
            }
        }
        lbl_80217118[e->kind90](e);
        if (e->flags7A8 & 1) {
            e->transform.position.x = 0.0f;
        }
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    a = e->objectFE0;
    if (a != NULL) {
        b = e->objectFE4;
        if (e->timer9D4 <= 0.0f) {
            e->timer9D8 = ClampToZero(e->timer9D8 - dt * 0.05f);
        }
        a->valueB4 = e->timer9D8 * 255.0f;
        b->valueB4 = e->timer9D8 * 255.0f;
        if (a->valueB4 <= 0.0f) {
            e->objectFE0 = NULL;
            e->objectFE4 = NULL;
        }
    }
    if (!(e->flags7A8 & 0x10)) {
        fn_800DD9A0(e, lbl_802172A4);
        fn_800DD9A0(e, lbl_802171C4);
        fn_800DD9A0(e, lbl_80217234);
        fn_800DD9A0(e, lbl_8021726C);
        fn_800DD9A0(e, lbl_802172A4);
        fn_800DD9A0(e, lbl_802172DC);
        fn_800DD9A0(e, lbl_80217314);
    }
    if (e->timer9D4 > 0.0f) {
        fn_800DD9A0(e, lbl_802176CC);
    }
    if (e->mode9BA == 0) {
        e->value9E4 -= fn_8019D6A4() * 0.10471976f;
    } else {
        e->value9E4 -= fn_8019D6A4() * 0.2443461f;
    }
    WRAP(e->value9E4);
    joint = fn_8019D610(e->value84, 4);
    PSMTXRotRad(m, 'y', e->value9E4);
    C_QUATMtx(joint->rotation, m);
    if (e->mode9BA == 0) {
        e->value9E8 -= fn_8019D6A4() * 0.20943952f;
    } else {
        e->value9E8 -= fn_8019D6A4() * 0.05235988f;
    }
    WRAP(e->value9E8);
    joint = fn_8019D610(e->value84, 5);
    PSMTXRotRad(m, 'y', -e->value9E8);
    C_QUATMtx(joint->rotation, m);
    if (e->flags7A8 & 0x80000000) {
        fn_8019C5C0(e);
    }
    fn_800DD4C4(e);
}
