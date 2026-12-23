#include "game.h"

/* These three functions share this file: their constants run back to back in the original
   (0x801F97A0..0x801F97E8), and the second pool, which has a double, both starts and ends off an
   8-byte boundary. */

typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
    u8 pad3C[0x3E - 0x3C];
    u8 value3E;
    u8 pad3F[0x5C - 0x3F];
    u32 flags5C;
} HitSource;

typedef struct HitInfo {
    u8 pad0[0x80];
    HitSource *source80;
    u8 pad84[0xC0 - 0x84];
    HitSource *sourceC0;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} HitInfo;

/* One of the entity's four 0x44-byte records at 0xA14. */
typedef struct Shape {
    u32 flags0;
    GameVec3 position4;
    u8 pad10[0x34 - 0x10];
    s32 value34;
    u8 pad38[0x44 - 0x38];
} Shape;

#define SHAPES(e) ((Shape *)((u8 *)(e) + 0xA14))

extern void (*lbl_80216B40[])(GameEntity *);
extern u8 lbl_80216B90[], lbl_80216BC8[], lbl_80216C00[], lbl_80216C38[];
void fn_80018CE0(GameEntity *);
/* The interleaved parameter order reproduces the original argument setup. */
void *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, int e, f32 y, f32 z, u8 f, u8 group);
void fn_800A0740(GameEntity *, int);
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_800EA618(void *, GameEntity *, int);
u32 fn_8019D630(void);
void fn_801A8D30(GameEntity *, f32);
void fn_8019CAC0(void *);
void fn_800A28EC(GameEntity *, int);
int fn_800C3358(void *, int);
void fn_800A402C(GameEntity *);
void fn_800DD9A0(GameEntity *, void *);
void fn_800DD4C4(GameEntity *);
void fn_800A0A24(GameEntity *, int);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800A270C(GameEntity *, s32);

/* Per-frame update: gravity, ground clamp, then the handler for kind90 */
void fn_8004147C(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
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
            e->value7EC -= dt * 1.8f;
            if (e->flags174 & 0x200) {
                e->value7EC += dt * 0.17999999f;
                if (e->value7EC < -4.4f) {
                    e->value7EC = -4.4f;
                }
            } else if (e->value7EC < -22.0f) {
                e->value7EC = -22.0f;
            }
            e->transform.position.y += e->value7EC * dt;
        }
        if (e->transform.position.y <= e->referenceY) {
            int zero = 0;
            e->value260 = e->referenceY;
            e->flags7E8 = zero;
            e->value7EC = 0.0f;
            e->transform.position.y = e->referenceY;
            e->speed7F0 = 0.0f;
            e->state7E7 = zero;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_80216B40[e->kind90](e);
        } else {
            e->state830 = 0;
        }
        if (!(e->flags790 & 0x10) && (e->flags7A8 & 1)) {
            e->transform.position.x = 0.0f;
        }
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    if ((s32)e->flags7A8 < 0) {
        if (e->objectFEC != 0) {
            if (fn_800C3358(e->objectFEC, 0x823D)) {
                fn_8019CAC0(e->objectFEC);
            }
            e->objectFEC = 0;
        }
        if (e->objectFF0 != 0) {
            if (fn_800C3358(e->objectFF0, 0x823D)) {
                fn_8019CAC0(e->objectFF0);
            }
            e->objectFF0 = 0;
        }
        fn_800A402C(e);
    } else {
        if (!(e->flags7A8 & 0x10)) {
            fn_800DD9A0(e, lbl_80216BC8);
            fn_800DD9A0(e, lbl_80216B90);
        }
        fn_800DD4C4(e);
        fn_800A0A24(e, 2);
    }
}

/* Reacts to the hits recorded in the block at 0x5E8; without a hit, to the player being near in z while
   flagsAA4 & 0x01000000 is set. Matching aid: the two arms that call fn_800A270C(e, 100) and go to hurt
   are one condition split in two. */
void fn_800416D0(GameEntity *e) {
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    GameEntity *player = &lbl_802C6280;
    HitSource *source;
    u32 kind;
    f32 dz;

    if (e->kind90 == 3) {
        return;
    }
    if ((s16)e->value1050 > 0 && hit->count102 != 0) {
        source = hit->sourceC0;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
            if (lbl_803381B0->value5245A != 0 || (*(u32 *)&e->kind90 & 0xFFFF0000) == 0x02070000) {
                if (source->flags38 & 0x40) {
                    fn_800FE8C0(e, 2, 6);
                } else if (source->flags38 & 0x10) {
                    fn_800FE8C0(e, 2, 5);
                } else {
                    fn_800FE8C0(e, 2, 4);
                }
                if (e->state7E7 != 0) {
                    fn_800A270C(e, 50);
                } else {
                    fn_800A270C(e, 100);
                }
            } else {
                fn_800FE8C0(e, 2, 7);
            }
        } else if (source->flags38 & 0x400) {
            fn_800FE8C0(e, 2, 7);
            return;
        }
        if (e->state1041 == 1) {
            return;
        }
        fn_800FE8C0(e, 2, 2);
        if (e->state830 != 0xFF) {
            if (e->state7E7 != 0) {
                fn_800A270C(e, 50);
            } else {
                fn_800A270C(e, 100);
            }
        }
        return;
    }
    if (hit->count102 == 0) {
        if (lbl_803381B0->flagsAA4 & 0x01000000) {
            if (e->kind90 == 2) {
                return;
            }
            kind = *(u32 *)&e->kind90 & 0xFFFF0000;
            if (kind == 0x01060000 || kind == 0x01070000 || kind == 0x01020000 || kind == 0x01030000) {
                return;
            }
            if (e->timer7DC > 0.0f) {
                return;
            }
            dz = e->transform.position.z - player->transform.position.z;
            if (dz < 0.0f) {
                dz = -dz;
            }
            if (dz < 400.0) {
                fn_800FE8C0(e, 2, 8);
            }
            return;
        }
        if (e->kind90 == 2 && (e->state91 >= 3 && e->state91 <= 6)) {
            goto check;
        }
        return;
    }
    source = hit->source80;
    if (source->value3E == 1) {
        e->value105A = 1;
    } else {
        e->value105A = 0;
    }
    source = hit->sourceC0;
    if (lbl_803381B0->value5245A == 0) {
        if ((source->flags38 & 0x10000000) || (source->flags5C & 8)) {
            fn_800FE8C0(e, 2, 2);
        } else if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_800A270C(e, 100);
            goto hurt;
        } else if ((source->flags38 & 0x800) || e->countA0 != 0) {
            fn_800A270C(e, 100);
            goto hurt;
        } else {
            fn_800FE8C0(e, 2, 2);
        }
    }
    if (e->state830 != 0xFF) {
        if (e->state7E7 != 0) {
            fn_800A270C(e, 50);
        } else {
            fn_800A270C(e, 100);
        }
    }
    kind = *(u32 *)&e->kind90 & 0xFFFF0000;
    if (kind == 0x02060000 || kind == 0x02050000 || kind == 0x02040000) {
        goto reset;
    }
    if (e->valueFAC <= 0 && !(lbl_803381B0->flagsAA4 & 0x40000000)) {
        fn_800FE8C0(e, 3, 0);
        return;
    }
    if (source->flags38 & 0x100000) {
        return;
    }
    if (source->flags38 & 0x400) {
        goto hurt;
    }
    if (e->kind90 != 2 || !(e->state91 >= 3 && e->state91 <= 6)) {
        return;
    }
check:
    source = hit->sourceC0;
    if (source == 0 || !(source->flags38 & 0x400)) {
        goto reset;
    }
hurt:
    if (e->state1041 == 1) {
        fn_800FE8C0(e, 2, 1);
    } else {
        fn_800FE8C0(e, 2, 0);
    }
    return;
reset:
    e->pad9A[0] = 0; /* the byte at 0x9A */
    e->flags7A8 |= 1;
    e->value7C4 = 10.0f;
    e->timerB0 = 0.0f;
    if (e->state95 <= 1) {
        if (e->objectFEC != 0) {
            fn_8019CAC0(e->objectFEC);
            e->objectFEC = 0;
        }
        if (e->objectFF0 != 0) {
            fn_8019CAC0(e->objectFF0);
            e->objectFF0 = 0;
        }
    }
}

/* Sets up the records at 0xA14, the starting valueFAC and, for higher state95 values, two linked objects */
void fn_80041B48(GameEntity *e) {
    GameEntity *child;

    e->flags8C |= 0x01000000;
    SHAPES(e)[0].value34 = 2;
    SHAPES(e)[0].position4.x = 0.0f;
    SHAPES(e)[0].position4.y = 469.99997f;
    SHAPES(e)[0].position4.z = 95.0f;
    SHAPES(e)[1].value34 = 2;
    SHAPES(e)[1].position4.x = 0.0f;
    SHAPES(e)[1].position4.y = 469.99997f;
    SHAPES(e)[1].position4.z = 0.0f;
    SHAPES(e)[2].value34 = 3;
    SHAPES(e)[2].position4.x = 0.0f;
    SHAPES(e)[2].position4.y = 110.0f;
    SHAPES(e)[2].position4.z = 95.0f;
    SHAPES(e)[3].value34 = 2;
    SHAPES(e)[3].position4.x = 0.0f;
    SHAPES(e)[3].position4.y = 0.0f;
    SHAPES(e)[3].position4.z = -95.0f;
    e->value2E8 = 100.0f;
    fn_800DD9A0(e, lbl_80216C00);
    fn_800DD9A0(e, lbl_80216C38);
    *(f32 *)((u8 *)e + 0x1048) = 110.0f;
    *(f32 *)((u8 *)e + 0x104C) = 40.0f;
    e->value2CA = 2;
    e->state7E7 = 1;
    e->value7D7 = (fn_8019D630() & 1) + 1;
    fn_801A8D30(e, 1.0f);
    e->flags17C &= ~0x01000000;
    e->flags17C &= ~0x00400000;
    if (e->state95 <= 1) {
        e->valueFAC = 800;
        e->valueFAC += (fn_8019D630() & 1) * 100;
        e->valueFAC += (fn_8019D630() & 1) * 100;
        e->flags17C &= ~0x8000;
        e->value832 = 30;
        e->value1265 = 1;
    } else {
        e->valueFAC = 600;
        e->valueFAC += (fn_8019D630() & 1) * 100;
        e->valueFAC += (fn_8019D630() & 1) * 100;
        e->value832 = 20;
        e->value1265 = 1;
        child = fn_8009F3C4(-1, 0x122007, 0xE, 0, 0.0f, 0xFF, 0.0f, 0x202, 0.0f, -50.0f, e->value831,
                            e->group794);
        if (child != 0) {
            fn_800EA618(&child->unk250, e, 1);
        }
        child = fn_8009F3C4(-1, 0x122017, 0x52, 0, 0.0f, 0xFF, 0.0f, 0x202, 0.0f, -50.0f, e->value831,
                            e->group794);
        if (child != 0) {
            fn_800EA618(&child->unk250, e, 1);
            e->alpha277 = 100;
        }
        e->flags17C &= ~0x10000000;
    }
    fn_80018CE0(e);
    fn_800E348C(e, 0x58, 0, 0x80000401, 0);
    fn_800FE8C0(e, 1, 1);
    fn_800A0740(e, e->valueFAC);
}
