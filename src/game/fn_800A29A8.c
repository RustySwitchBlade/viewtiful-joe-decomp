#include "game.h"

/* A collision object, as in fn_800FB054. */
typedef struct {
    u8 pad0[0x28];
    GameEntity *owner;    /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    u32 flags38;
    u8 pad3C[0x3F - 0x3C];
    s8 value3F;
    u8 pad40[0x5C - 0x40];
    u32 flags5C;
} HitObj;

typedef struct {
    HitObj *a[16];    /* +0x00 (entity+0x5E8) */
    HitObj *b[16];    /* +0x40 */
    HitObj *c[16];    /* +0x80 */
    HitObj *d[16];    /* +0xC0 */
    s16 countA;       /* +0x100 */
    s16 countB;       /* +0x102 */
} HitList;

/* The entity as this function sees it, with the fields game_entity.h does not name. */
typedef struct {
    GameTransform transform;
    u8 pad78[0x174 - 0x78];
    u32 flags174;
    u32 flags178;
    u8 pad17C[0x5E8 - 0x17C];
    HitList hits;          /* 0x5E8 */
    u8 pad6EC[0x790 - 0x6EC];
    u32 flags790;
    u8 pad794[0x7A8 - 0x794];
    u32 flags7A8;
    u8 pad7AC[0x7DC - 0x7AC];
    f32 timer7DC;
    u8 pad7E0[0x7E7 - 0x7E0];
    u8 state7E7;
    u8 pad7E8[0x7F4 - 0x7E8];
    s16 sound7F4;          /* -1: fn_800A29A8 chooses one, -2: none */
    s16 sound7F6;          /* the same, while Game's value5244E is 0 or 1 */
    u8 pad7F8[0x820 - 0x7F8];
    GameVec3 target820;
    u32 flags82C;
    u8 state830;
    u8 pad831[0xFAC - 0x831];
    s16 valueFAC;
    u8 padFAE[0xFB6 - 0xFAE];
    u16 countFB6;
    u8 padFB8[0x1040 - 0xFB8];
    u8 flag1040;
    u8 pad1041[0x1050 - 0x1041];
    s16 value1050;
    u8 pad1052[0x1058 - 0x1052];
    u16 value1058;
    u8 pad105A[0x105D - 0x105A];
    u8 value105D;
    u8 pad105E[0x10E4 - 0x105E];
    u8 flag10E4;
    u8 pad10E5[0x110C - 0x10E5];
    s32 value110C;
} HitEntity;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xF1];
    u8 valueF1;
    u8 padF2[0xA88 - 0xF2];
    u32 flagsA88;
    u8 padA8C[0xAA4 - 0xA8C];
    u32 flagsAA4;
    u8 padAA8[0x5244E - 0xAA8];
    u8 value5244E;
    u8 pad5244F[0x52453 - 0x5244F];
    u8 value52453;
    u8 pad52454[0x5245A - 0x52454];
    u8 value5245A;
} GameHitWords;
#define GW ((GameHitWords *)lbl_803381B0)

s32 fn_8019D630(void);
s32 fn_80129D10(s32, u16);
s32 fn_80129E1C(HitEntity *, u16, s32);
s32 fn_800E95A8(const GameTransform *, const GameTransform *);
void fn_800FE8C0(HitEntity *, s32, s32);
void fn_800FE8EC(HitObj *, GameVec3 *);

/* Resolves the first hit of an entity's second hit list: plays a sound, sets the entity's hit
   fields and picks its next state. Returns 0 if there is no hit or it is rejected, else 1. */
s32 fn_800A29A8(HitEntity *e, s32 value) {
    HitList *hits = &e->hits;
    HitEntity *player = (HitEntity *)&lbl_802C6280;
    HitObj *rec;
    HitObj *other;

    e->flags82C = 0;
    if (hits->countB == 0) {
        return 0;
    }
    rec = hits->d[0];
    if (GW->value5244E > 1) {
        if (e->sound7F4 != -2) {
            if (e->sound7F4 == -1) {
                s32 pick = fn_8019D630() & 3;

                if (rec->flags38 & 0x200000) {
                    fn_80129D10(0, 0x50);
                } else if ((e->flags7A8 & 0x1000) && (GW->flagsAA4 & 0x40000000)) {
                    switch (pick) {
                    case 0:
                        fn_80129D10(0, 0x9E);
                        fn_80129D10(0, 0x9F);
                        break;
                    case 1:
                    case 3:
                        fn_80129D10(0, 0xA0);
                        fn_80129D10(0, 0xA1);
                        break;
                    case 2:
                    default:
                        fn_80129D10(0, 0xA2);
                        fn_80129D10(0, 0xA3);
                        break;
                    }
                } else if (e->value1050 > 0 && value <= 0) {
                    fn_80129D10(0, 0x3E);
                } else if (e->state830 == 0xFF && value <= 0) {
                    fn_80129D10(0, 0x3D);
                } else if (GW->flagsAA4 & 0x40000000) {
                    switch (pick) {
                    case 0:
                        fn_80129D10(0, 0x9E);
                        fn_80129D10(0, 0x9F);
                        break;
                    case 1:
                    case 3:
                        fn_80129D10(0, 0xA0);
                        fn_80129D10(0, 0xA1);
                        break;
                    case 2:
                    default:
                        fn_80129D10(0, 0xA2);
                        fn_80129D10(0, 0xA3);
                        break;
                    }
                } else {
                    switch (pick) {
                    case 0:
                        fn_80129D10(0, 0x98);
                        fn_80129D10(0, 0x99);
                        break;
                    case 1:
                    case 3:
                        fn_80129D10(0, 0x9A);
                        fn_80129D10(0, 0x9B);
                        break;
                    case 2:
                    default:
                        fn_80129D10(0, 0x9C);
                        fn_80129D10(0, 0x9D);
                        break;
                    }
                }
            } else {
                fn_80129E1C(e, e->sound7F4, 0);
            }
        }
    } else {
        if (e->sound7F6 != -2) {
            if (e->sound7F6 == -1) {
                if (rec->flags38 & 0x200000) {
                    fn_80129D10(0, 0x50);
                } else if ((e->flags7A8 & 0x1000) && (GW->flagsAA4 & 0x40000000)) {
                    switch (fn_8019D630() & 3) {
                    case 0:
                        fn_80129D10(0, 0xB4);
                        fn_80129D10(0, 0xB5);
                        break;
                    case 1:
                    case 3:
                        fn_80129D10(0, 0xB6);
                        fn_80129D10(0, 0xB7);
                        break;
                    case 2:
                    default:
                        fn_80129D10(0, 0xB8);
                        fn_80129D10(0, 0xB9);
                        break;
                    }
                } else if (e->value1050 > 0 && value <= 0) {
                    fn_80129D10(0, 0x3E);
                } else if (e->state830 == 0xFF) {
                    fn_80129D10(0, 0x3D);
                } else if (GW->flagsAA4 & 0x40000000) {
                    switch (fn_8019D630() & 3) {
                    case 0:
                        fn_80129D10(0, 0xB4);
                        fn_80129D10(0, 0xB5);
                        break;
                    case 1:
                    case 3:
                        fn_80129D10(0, 0xB6);
                        fn_80129D10(0, 0xB7);
                        break;
                    case 2:
                    default:
                        fn_80129D10(0, 0xB8);
                        fn_80129D10(0, 0xB9);
                        break;
                    }
                } else if (player->flag10E4 != 0) {
                    if (fn_8019D630() & 1) {
                        fn_80129D10(0, 0x94);
                    } else {
                        fn_80129D10(0, 0x95);
                    }
                } else {
                    if (fn_8019D630() & 1) {
                        fn_80129D10(0, 0x37);
                    } else {
                        fn_80129D10(0, 0x38);
                    }
                }
            } else {
                fn_80129E1C(e, e->sound7F6, 0);
            }
        }
    }

    e->value105D = 0;
    rec = hits->d[0];
    e->value1058 = rec->value3F * 10;
    if (GW->valueF1 == 0 && (GW->flagsAA4 & 0x49000000)) {
        e->value1058 *= 2;
    }
    if (rec->flags38 & 0x400) {
        e->value1058 += e->value1058 / 2;
    }
    fn_800FE8EC(rec, &e->target820);
    if (!(rec->flags38 & 0x20000000)) {
        e->flags82C |= 0x80000000;
    }
    if (rec->flags5C & 8) {
        e->flags82C |= 2;
    }
    other = hits->c[0];
    if (rec->flags38 & 0x2000000) {
        other->flags5C |= 0x1000;
    } else if (player->value110C != 0 && !(rec->flags38 & 0x100000) && !(player->flags174 & 0x80)) {
        other->flags5C |= 0x1000;
    }
    if (e->flags790 & 0x10) {
        return 1;
    }
    if (rec->flags38 & 0x1000) {
        GW->flagsA88 |= 0x1000000;
        fn_800FE8C0(e, 3, 0);
        return 1;
    }
    if (GW->value5245A != 0) {
        e->timer7DC = 0.0f;
        if (e->valueFAC <= 0) {
            fn_800FE8C0(e, 3, 0);
        } else if (rec->flags38 & 0x100000) {
            fn_800FE8C0(e, 2, 3);
        } else if (rec->flags38 & 0x40) {
            fn_800FE8C0(e, 2, 6);
        } else if (rec->flags38 & 0x10) {
            fn_800FE8C0(e, 2, 5);
        } else {
            fn_800FE8C0(e, 2, 4);
        }
        return 1;
    }

    if (!(rec->flags38 & 0x2000)) {
        if (e->state830 == 0xF0) {
            return 0;
        }
        if (e->value1050 > 0) {
            if (value <= 0) {
                return 0;
            }
            e->value105D = 1;
        } else if (e->state830 == 0xFF) {
            return 0;
        }
    }
    e->flag1040 = 0;
    if ((e->flags178 & 0x200) && !(rec->flags38 & 0x100000) &&
        fn_800E95A8(&e->transform, &rec->owner->transform)) {
        e->flag1040 = 1;
        return 0;
    }
    e->state830 = 0x80;
    if (value <= 0) {
        e->countFB6++;
    }
    if (rec->flags38 & 0x2000000) {
        e->flags7A8 |= 0x200;
    } else if (player->value110C != 0 && !(rec->flags38 & 0x100000) && !(player->flags174 & 0x80)) {
        e->flags7A8 |= 0x200;
    } else {
        e->flags7A8 &= ~0x200;
    }
    if (rec->flags38 & 0x4000000) {
        e->flags7A8 |= 0x400;
    } else {
        e->flags7A8 &= ~0x400;
    }
    if (e->valueFAC <= 0) {
        fn_800FE8C0(e, 3, 0);
        return 1;
    }
    if ((GW->flagsAA4 & 0x40000000) && GW->value52453 != 0 &&
        ((e->flags7A8 & 0x100) || e->timer7DC > 0.0f || value == 2)) {
        if (rec->flags38 & 0x100000) {
            fn_800FE8C0(e, 2, 3);
        } else if (rec->flags38 & 0x40) {
            fn_800FE8C0(e, 2, 6);
        } else if (rec->flags38 & 0x10) {
            fn_800FE8C0(e, 2, 5);
        } else {
            fn_800FE8C0(e, 2, 4);
        }
        return 1;
    }
    if (rec->flags38 & 0x8000000) {
        fn_800FE8C0(e, 2, 3);
    } else if (rec->flags38 & 0x800) {
        fn_800FE8C0(e, 2, 3);
    } else if (rec->flags38 & 0x40) {
        fn_800FE8C0(e, 2, 1);
    } else if (e->state7E7 != 0) {
        fn_800FE8C0(e, 2, 2);
    } else {
        fn_800FE8C0(e, 2, 0);
    }
    return 1;
}
