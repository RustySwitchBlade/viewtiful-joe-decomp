#include "game.h"

/* fn_8000C8E4 and fn_8000CEC4 share this file: their constants run back to back in the
   original (0x801F7130..0x801F717C), and the first pool ends off its 8-byte alignment. */

/* The object an entity's hit list points to. */
typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
    u8 pad3C[0x3E - 0x3C];
    u8 value3E;
} HitSource;

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0x80];
    HitSource *source80;
    u8 pad84[0xC0 - 0x84];
    HitSource *sourceC0;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} HitInfo;

/* The bytes at 0xFA8 as this function uses them: a copy of the entity's 0x90-0x93. */
typedef struct SavedState {
    u32 pad0[0xFA8 / 4];
    u8 kindFA8;
    u8 stateFA9;
    u8 stateFAA;
    u8 stateFAB;
} SavedState;

#define SAVED(e) ((SavedState *)(e))

void fn_800FA450(GameEntity *, s32);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800A270C(GameEntity *, s32);
void fn_800A1B68(GameEntity *);
u32 fn_8019D630(void);
int fn_80129E1C(GameEntity *, int, int);

static inline f32 absf(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

/* Chooses an entity's next state from its hit block, its own flags and the Game flags. */
void fn_8000C8E4(GameEntity *e) {
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    GameEntity *player = &lbl_802C6280;
    HitSource *source;

    if (e->kind90 == 3) {
        if ((SAVED(e)->kindFA8 == 2 && SAVED(e)->stateFA9 == 6) ||
            (SAVED(e)->kindFA8 == 2 && SAVED(e)->stateFA9 == 5) ||
            (SAVED(e)->kindFA8 == 2 && SAVED(e)->stateFA9 == 4)) {
            fn_800FA450(player, 1);
            SAVED(e)->kindFA8 = e->kind90;
            SAVED(e)->stateFA9 = e->state91;
            SAVED(e)->stateFAA = e->state92;
            SAVED(e)->stateFAB = e->state93;
        }
        return;
    }
    if ((s16)e->value1050 > 0 && hit->count102 != 0) {
        source = hit->sourceC0;
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
            if (lbl_803381B0->value5245A == 0) {
                if (e->flags7A8 & 0x1000) {
                    if (source->flags38 & 0x800) {
                        fn_800FE8C0(e, 2, 3);
                    } else if (source->flags38 & 0x40) {
                        fn_800FE8C0(e, 2, 1);
                    } else if (e->state7E7 != 0) {
                        fn_800FE8C0(e, 2, 2);
                    } else {
                        fn_800FE8C0(e, 2, 0);
                    }
                    fn_800A270C(e, 100);
                    if (e->valueFAC <= 0) {
                        fn_800FE8C0(e, 3, 0);
                    }
                    return;
                }
                if (!(e->kind90 == 2 && e->state91 == 7)) {
                    fn_800FE8C0(e, 2, 7);
                    return;
                }
            }
            if (source->flags38 & 0x40) {
                fn_800FE8C0(e, 2, 6);
            } else if (source->flags38 & 0x10) {
                fn_800FE8C0(e, 2, 5);
            } else {
                fn_800FE8C0(e, 2, 4);
            }
            fn_800A270C(e, 100);
            return;
        }
        if (source->flags38 & 0x400) {
            fn_800FE8C0(e, 2, 7);
            return;
        }
        if (e->state1041 == 1) {
            return;
        }
        if ((e->kind90 == 1 && e->state91 == 2) || (e->kind90 == 1 && e->state91 == 0xD) ||
            (e->kind90 == 1 && e->state91 == 0xE)) {
            return;
        }
        if (e->value105D == 1) {
            fn_800A270C(e, 100);
        } else if (e->value105D == 0) {
            fn_800FE8C0(e, 1, 10);
        }
        return;
    }
    if (hit->count102 == 0) {
        if (!(lbl_803381B0->flagsAA4 & 0x01000000) || e->kind90 == 2) {
            return;
        }
        if ((e->kind90 == 1 && e->state91 == 6) || (e->kind90 == 1 && e->state91 == 7) ||
            (e->kind90 == 1 && e->state91 == 0x27)) {
            return;
        }
        if (e->timer7DC > 0.0f) {
            return;
        }
        if (absf(e->transform.position.z - player->transform.position.z) < 150.0) {
            if (e->state94 == 8 || e->state94 == 0x81 || e->state94 == 0x14 || e->state94 == 0xF) {
                return;
            }
            if ((e->state94 == 0 && e->state95 == 1) || (e->state94 == 0xC2 && e->state95 == 1) ||
                (e->state94 == 0xC3 && e->state95 == 1)) {
                return;
            }
            fn_800FE8C0(e, 2, 8);
        }
        return;
    }
    source = hit->source80;
    if (source->value3E == 2) {
        e->value105A = 0;
    } else {
        e->value105A = 1;
    }
    if (e->state830 != 0xFF) {
        fn_800A270C(e, 100);
    }
    if ((e->kind90 == 2 && e->state91 == 6) || (e->kind90 == 2 && e->state91 == 5) ||
        (e->kind90 == 2 && e->state91 == 4)) {
        return;
    }
    if (e->valueFAC <= 0) {
        fn_800FE8C0(e, 3, 0);
        return;
    }
    source = hit->sourceC0;
    if (source->flags38 & 0x08000000) {
        e->state93 = 1;
    }
    if (e->state94 == 8 || e->state94 == 0x81 || e->state94 == 0x14 || e->state94 == 0xF) {
        if (e->countFB6 > 3 && e->state7E7 != 0) {
            fn_800A1B68(e);
            e->flags7A8 &= ~0x100;
            e->timer7DC = 0.0f;
            e->countFB6 = 0;
            if (e->state94 == 0x14) {
                switch ((int)(fn_8019D630() & 3)) {
                case 0:
                    fn_80129E1C(e, 0x3F, 0);
                    break;
                case 1:
                default:
                    fn_80129E1C(e, 0x40, 0);
                    break;
                case 2:
                case 3:
                    fn_80129E1C(e, 0x41, 0);
                    break;
                }
                if (e->state95 == 0) {
                    fn_800FE8C0(e, 1, 0x17);
                } else {
                    fn_800FE8C0(e, 1, 0x23);
                }
            } else {
                fn_800FE8C0(e, 1, 0xF);
            }
        }
        if (e->kind90 == 2 && e->state91 == 3 && (source->flags38 & 0x80)) {
            e->value7CC += 1.0f;
            if (e->state7E7 != 0) {
                e->state91 = 2;
            } else {
                e->state91 = 0;
            }
        }
    } else if (e->state94 == 0x4C) {
        if (source->flags38 & 0x80) {
            e->value7CC += 1.0f;
        }
        if (source->flags38 & 0x08000000) {
            e->state93 = 1;
        } else if (e->countFB6 > 2 && e->state7E7 != 0) {
            fn_800A1B68(e);
            e->flags7A8 &= ~0x100;
            e->timer7DC = 0.0f;
            e->countFB6 = 0;
            fn_800FE8C0(e, 1, 0x23);
        }
    }
}

/* One of the 0x44-byte records at 0xA14; only the fields set here are known. */
typedef struct Record44 {
    u32 flags0;
    GameVec3 offset;
    u8 pad10[0x34 - 0x10];
    u32 value34;
    u8 pad38[0x44 - 0x38];
} Record44;

#define RECORDS(e) ((Record44 *)&(e)->flagsA14)

extern const u8 lbl_80214660[];
extern const u8 lbl_802142E0[];

void fn_800DD9A0(GameEntity *, const void *);
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_80018CE0(GameEntity *);
void fn_801A8D30(GameEntity *, f32);
void fn_8005D564(GameEntity *, int, int);
void *fn_800E6EAC(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, GameEntity *owner);
void fn_800A3118(GameEntity *);
void fn_80018CF0(GameEntity *, int, int);
void fn_800A0740(GameEntity *, int);

/* Sets an entity's starting values (table, scale, flags, valueFAC and value832) by state94 and
   state95. */
void fn_8000CEC4(GameEntity *e) {
    e->flags8C |= 0x01000000;
    RECORDS(e)[0].value34 = 2;
    RECORDS(e)[0].offset.x = 0.0f;
    RECORDS(e)[0].offset.y = 469.99997f;
    RECORDS(e)[0].offset.z = 95.0f;
    RECORDS(e)[1].value34 = 2;
    RECORDS(e)[1].offset.x = 0.0f;
    RECORDS(e)[1].offset.y = 469.99997f;
    RECORDS(e)[1].offset.z = 0.0f;
    RECORDS(e)[2].value34 = 3;
    RECORDS(e)[2].offset.x = 0.0f;
    RECORDS(e)[2].offset.y = 110.0f;
    RECORDS(e)[2].offset.z = 95.0f;
    RECORDS(e)[3].value34 = 2;
    RECORDS(e)[3].offset.x = 0.0f;
    RECORDS(e)[3].offset.y = 0.0f;
    RECORDS(e)[3].offset.z = -130.0f;
    e->value2E8 = 100.0f;
    if (e->state94 == 0x14 || e->state94 == 0x4C) {
        fn_800DD9A0(e, lbl_80214660);
    } else {
        fn_800DD9A0(e, lbl_802142E0);
    }
    e->value832 = 10;
    e->value1265 = 1;
    *(f32 *)((u8 *)e + 0x1048) = 110.0f;
    *(f32 *)((u8 *)e + 0x104C) = 40.0f;
    fn_800E348C(e, 0, 0, 0x80000401, 0);
    fn_80018CE0(e);
    if (e->state94 == 8) {
        e->valueFAC = 4000;
        e->valueFAC += (fn_8019D630() & 3) * 100;
        e->value832 = 50;
        e->value1265 = 10;
        e->value78 *= 1.3f;
        e->value7C *= 1.3f;
        e->scale80 *= 1.3f;
        e->flags17C &= 0xFEBFBFFF;
        fn_801A8D30(e, 1.5f);
        fn_800FE8C0(e, 1, 12);
    } else if (e->state94 == 0x81) {
        e->valueFAC = 4000;
        e->valueFAC += (fn_8019D630() & 3) * 100;
        e->value832 = 100;
        e->value1265 = 10;
        e->value78 *= 1.3f;
        e->value7C *= 1.3f;
        e->scale80 *= 1.3f;
        e->flags17C &= 0xFEBFBFFF;
        fn_801A8D30(e, 1.5f);
        fn_800FE8C0(e, 1, 12);
    } else if (e->state94 == 0x14) {
        if (e->state95 == 1) {
            e->flags178 |= 0x00200000;
        }
        e->valueFAC = e->state95 * 1000 + 2000;
        e->value832 = e->state95 * 200 + 400;
        e->value1265 = 5;
        e->value78 *= 1.5f;
        e->value7C *= 1.5f;
        e->scale80 *= 1.5f;
        e->flags17C &= 0xFC3FFFFF;
        fn_8005D564(e, 0, 0);
        fn_801A8D30(e, 1.8f);
        e->handleB28 = fn_800E6EAC(-1, 7, 4, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, e);
        fn_800FE8C0(e, 1, 1);
        fn_800A3118(e);
    } else {
        if (e->state94 == 0x4C) {
            e->valueFAC = 2000;
            e->value832 = 30;
            e->value1265 = 1;
            e->value78 *= 1.3f;
            e->value7C *= 1.3f;
            e->scale80 *= 1.3f;
            e->flags17C &= 0xFC3FFFFF;
        } else {
            e->flags17C &= ~0x01000000;
            e->flags17C &= ~0x00400000;
            if (e->state94 == 0xF) {
                e->valueFAC = 2000;
                e->valueFAC += (fn_8019D630() & 3) * 100;
                e->value832 = 50;
                e->value1265 = 1;
                e->value1267 = 0;
                e->flags17C &= 0xFFFF0FFF;
                if (e->state95 == 1) {
                    e->flags17C |= 0x8000;
                }
                if (e->state95 == 2) {
                    e->flags17C |= 0x2000;
                }
            } else if (e->state94 == 0xA) {
                e->valueFAC = 1000;
                e->valueFAC += (fn_8019D630() & 3) * 100;
                e->value832 = 10;
                e->value1265 = 1;
            } else {
                e->valueFAC = 800;
                switch (e->state95) {
                case 0:
                    e->valueFAC = 800;
                    e->valueFAC += (fn_8019D630() & 1) * 100;
                    e->valueFAC += (fn_8019D630() & 1) * 100;
                    e->value832 = 10;
                    e->value1265 = 1;
                    e->flags17C &= 0xFFFF00FF;
                    break;
                case 1:
                    e->valueFAC = 1500;
                    e->valueFAC += (fn_8019D630() & 1) * 100;
                    e->valueFAC += (fn_8019D630() & 1) * 100;
                    e->value832 = 30;
                    e->value1265 = 1;
                    e->flags17C &= 0xFD7FF0FF;
                    break;
                case 2:
                    e->valueFAC = 1000;
                    e->valueFAC += (fn_8019D630() & 3) * 100;
                    e->value832 = 20;
                    e->value1265 = 1;
                    e->flags17C &= 0xFFFF0FFF;
                    break;
                }
            }
            fn_80018CF0(e, 0, 0);
            if (e->state94 == 0xC3) {
                e->valueFAC = e->valueFAC * 1.5f;
                e->value832 = (u16)e->value832 * 1.5f;
            }
            if (e->state94 == 0xC2) {
                e->valueFAC = e->valueFAC * 2.0f;
                e->value832 = (u16)e->value832 * 2.0f;
            }
        }
        e->count7D4 = 1;
        fn_801A8D30(e, 1.1f);
        fn_800FE8C0(e, 1, 1);
    }
    e->flags7A8 |= 1;
    fn_800A0740(e, e->valueFAC);
}

/* fn_8000D55C's first constant, read there by name: it fills the 8-aligned end of this pool. */
const f32 lbl_801F717C __attribute__((section(".rodata"))) = 180.0f;
