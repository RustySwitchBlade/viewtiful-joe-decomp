#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

#define WRAP(a)                 \
    while ((a) >= PI) {         \
        (a) -= TAU;             \
    }                           \
    while ((a) <= -PI) {        \
        (a) += TAU;             \
    }

#define GAME lbl_803381B0

/* The entity fields this file touches, by offset: an enemy that grabs and throws. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 state93;
    union {
        u32 word;
        struct {
            u8 kind, state, b2, b3;
        } b;
    } w94;
    u8 pad98[0xAC - 0x98];
    f32 timerAC;
    u8 padB0[0xD8 - 0xB0];
    u16 flagsD8;
    u8 padDA[0xF4 - 0xDA];
    f32 valueF4;
    u8 padF8[0x174 - 0xF8];
    u32 flags174;
    u8 pad178[0x2EC - 0x178];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x7A8 - 0x797];
    u32 flags7A8;
    u8 pad7AC[0x934 - 0x7AC];
    u32 value934;
    u8 pad938[0x9B6 - 0x938];
    s16 value9B6;
    u8 pad9B8[0x9D2 - 0x9B8];
    s16 value9D2;
    u8 pad9D4[4];
    f32 timer9D8;
    u8 pad9DC[0x9EC - 0x9DC];
    f32 value9EC;
    u8 pad9F0[0xA14 - 0x9F0];
    u32 flagsA14;
    u8 padA18[0xFB4 - 0xA18];
    s16 countFB4;
    u8 padFB6[0x1050 - 0xFB6];
    s16 value1050;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* A grab-table entry: eight bytes, the third the move the grab starts with. */
typedef struct {
    u8 frame0;
    u8 frame1;
    u8 move2;
    u8 byte3;
    u8 pad4;
    u8 sound5;
    u8 pad6;
    u8 sound7;
} GrabEntry;

/* A damage record (fn_800DD9A0): 0x38 bytes with the size at 0x1C and, at 0x2E, the part fn_800EA618 attaches the
   hit to. */
typedef struct {
    u8 pad0[0x1C];
    GameVec3 size;
    u8 pad28[0x2E - 0x28];
    u8 part2E;
    u8 pad2F[0x38 - 0x2F];
} DamageRecord;

extern u8 lbl_80216820[][8];
extern u8 lbl_80217040[][8];
extern DamageRecord lbl_80216580[];
extern DamageRecord lbl_80216628[];
extern DamageRecord lbl_802162E0[];

f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800FE8C0(Actor *, int, int);
f32 fn_8019D6A4(void);
int fn_800A42C4(Actor *, u32, int, int, int);
int fn_80129E1C(Actor *, int, int);
void fn_800A1780(Actor *, const GameVec3 *, f32);
u32 fn_8019D630(void);
int fn_800FAC90(Actor *, int, f32);
int fn_800E36CC(Actor *);
int fn_800FE6DC(Actor *, const GrabEntry *, int);
void fn_800FAD58(int, Actor *);
void fn_800DD9A0(Actor *, const void *);
s32 fn_80129D10(s32, s32);
void fn_8003BCFC(Actor *);

/* An enemy's grab-and-throw sequence: turns toward the player, picks a throw (state93), winds
   up, grabs, throws with a damage record, then waits for the hold to end. */
void fn_80036EC0(Actor *e) {
    DamageRecord rec;
    GameVec3 v;
    Actor *p = PLAYER;
    f32 step = GAME->value52484 * e->value9EC;
    f32 f;
    s32 r;
    u8 pick;
    DamageRecord *dmg;

    e->rotation.y += fn_800E9358(&e->position, &p->position, e->rotation.y, step * (6.0f * PI / 180.0f));
    WRAP(e->rotation.y)
    switch (e->state92) {
    case 0:
        e->flagsA14 &= ~0x60000000;
        e->flagsA14 |= 0x80000000;
        if (e->w94.b.kind == 6) {
            e->value9B6++;
            if (e->value9B6 > 2) {
                if (e->w94.b.state == 0) {
                    fn_800FE8C0(e, 1, 7);
                } else {
                    fn_800FE8C0(e, 1, 6);
                }
                e->value9B6 = 0;
                break;
            }
        }
        e->state92++;
        break;
    case 1:
        f = fn_8019D6A4();
        if ((e->w94.word & 0xFFFF0000) == 0x06020000) {
            if (f < 0.2f) {
                e->state93 = 0;
            } else if (f < 0.4f) {
                e->state93 = 1;
            } else if (f <= 1.0f) {
                e->state93 = 2;
            }
        } else if (e->w94.b.kind == 6) {
            if (f < 0.5f) {
                e->state93 = 0;
            } else if (f < 1.0f) {
                e->state93 = 1;
            }
        } else {
            if (f < 0.4f) {
                e->state93 = 0;
            } else if (f < 0.8f) {
                e->state93 = 1;
            } else if (f <= 1.0f) {
                e->state93 = 2;
            }
        }
        e->value934 = 0;
        if (e->state93 != 2) {
            v.x = 0.0f;
            if (e->state93 & 1) {
                v.y = 110.0f;
            } else {
                v.y = 30.0f;
            }
            if (e->rotation.y > PI / 2) {
                v.z = -85.0f;
            } else {
                v.z = 85.0f;
            }
        }
        switch (e->state93) {
        case 1:
            if (e->w94.b.kind == 6) {
                fn_800A42C4(e, 0x2C, 0, 0, 5);
                fn_80129E1C(e, 0x19, 1);
            } else {
                fn_800A42C4(e, 0x80000004, 0, 0, 5);
                if (e->rotation.y > PI / 2) {
                    v.z = -90.0f;
                } else {
                    v.z = 90.0f;
                }
            }
            break;
        case 0:
            if (e->w94.b.kind == 6) {
                fn_800A42C4(e, 0x2D, 0, 0, 5);
                fn_80129E1C(e, 0x1A, 1);
            } else {
                fn_800A42C4(e, 0x80000005, 0, 0, 5);
                if (e->rotation.y > PI / 2) {
                    v.z = -120.0f;
                } else {
                    v.z = 120.0f;
                }
            }
            break;
        case 2:
            if (e->w94.b.kind == 6) {
                fn_80129E1C(e, 0x1A, 1);
                v.x = 0.0f;
                if (e->rotation.y > PI / 2) {
                    v.z = -85.0f;
                } else {
                    v.z = 85.0f;
                }
                v.y = 110.0f;
                fn_800A1780(e, &v, 1.1f);
                v.y = 30.0f;
                fn_800A1780(e, &v, 1.1f);
                fn_800A42C4(e, 0x80000001, 0, 1, 5);
            } else {
                fn_800A42C4(e, 0x2E, 0, 0, 5);
            }
            break;
        }
        if (e->w94.b.kind == 0xC) {
            pick = fn_8019D630() % 3;
            if (pick == 0) {
                fn_80129E1C(e, 3, 1);
            } else if (pick == 1) {
                fn_80129E1C(e, 4, 1);
            } else if (pick == 2) {
                fn_80129E1C(e, 5, 1);
            }
        }
        if (e->state93 != 2) {
            fn_800A1780(e, &v, 1.1f);
        }
        e->countFB4 = 0;
        e->timerAC = 0.0f;
        e->state92++;
        /* fall through */
    case 2:
        r = fn_800FAC90(e, e->state93, 40000.0f);
        if (e->w94.b.kind == 0xC) {
            if (e->flags174 & 0x10000) {
                r = 1;
            }
            if (e->valueF4 > 61.0f) {
                r = 1;
            }
        }
        e->timerAC += step;
        if ((fn_800E36CC(e) && e->timerAC > 65.0f) || r > 0) {
            e->state92++;
        }
        break;
    case 3:
        switch (e->state93) {
        case 1:
            if (e->w94.b.kind == 6) {
                fn_80129E1C(e, 6, 1);
            } else {
                fn_80129E1C(e, 6, 1);
            }
            fn_80129E1C(e, 0x2A, 1);
            break;
        case 0:
            if (e->w94.b.kind == 6) {
                fn_80129E1C(e, 7, 1);
            } else {
                fn_80129E1C(e, 6, 1);
            }
            fn_80129E1C(e, 0x2B, 1);
            break;
        case 2:
            if (e->w94.b.kind == 6) {
                fn_80129E1C(e, 7, 1);
            } else {
                fn_80129E1C(e, 6, 1);
            }
            fn_80129E1C(e, 0x2B, 1);
            break;
        }
        e->state92++;
        break;
    case 4:
        if (e->w94.b.kind == 6) {
            fn_800A42C4(e, lbl_80216820[e->state93][2], 0, 0, 5);
        } else {
            fn_800A42C4(e, lbl_80217040[e->state93][2], 0, 0, 5);
        }
        e->value796 = 0;
        e->state92++;
        if (e->w94.b.kind == 6) {
            if (e->rotation.y < PI / 2) {
                e->flagsD8 |= 0x100;
            } else {
                e->flagsD8 &= ~0x100;
            }
            if (e->state93 == 1) {
                e->value9D2 = 1;
            }
        }
        e->angle2EC = e->rotation.y;
        /* fall through */
    case 5:
        e->flags7A8 |= 0x20;
        if (fn_800FE6DC(e, (const GrabEntry *)lbl_80216820[e->state93], e->value796)) {
            r = fn_800FAC90(e, e->state93, 40000.0f);
            if (e->state92 != 2 && r > 0) {
                if (e->value796 == 0) {
                    fn_800FAD58(r, e);
                }
                e->value796 = 1;
                e->flagsA14 |= 0x40000000;
                e->timerAC = 10.0f;
                e->state92++;
            }
            switch (e->state93) {
            case 1:
                dmg = lbl_80216580;
                if (e->w94.b.kind == 6) {
                    if (e->angle2EC == 0.0f) {
                        dmg->part2E = 0xB;
                    } else {
                        dmg->part2E = 7;
                    }
                } else {
                    dmg->part2E = 0x10;
                }
                fn_800DD9A0(e, dmg);
                break;
            case 0:
                dmg = lbl_80216628;
                if (e->w94.b.kind == 6) {
                    if (e->angle2EC == 0.0f) {
                        dmg->part2E = 0x10;
                    } else {
                        dmg->part2E = 0x13;
                    }
                } else {
                    dmg->part2E = 0x10;
                }
                fn_800DD9A0(e, dmg);
                break;
            case 2:
                rec = lbl_802162E0[15];
                rec.part2E = 0x13;
                rec.size.x = rec.size.y = rec.size.z = rec.size.x * 2.0f;
                fn_800DD9A0(e, &rec);
                break;
            }
        }
        /* fall through */
    case 6:
        if (e->flagsA14 & 0x40000000) {
            e->timerAC -= step;
            if (e->timerAC < 0.0f && !(e->flagsA14 & 0x20000000)) {
                e->flagsA14 |= 0x4000;
                e->flagsA14 &= ~0x80000000;
                e->timer9D8 = 180.0f;
                if (!(e->flagsA14 & 0x10000000)) {
                    if (e->value1050 != 0) {
                        fn_80129D10(0, 0x40);
                    }
                    fn_8003BCFC(e);
                }
                e->flagsA14 |= 0x20000000;
            }
        }
        if (fn_800E36CC(e)) {
            if (e->flagsA14 & 0x40000000) {
                if (!(e->flagsA14 & 0x20000000)) {
                    e->flagsA14 |= 0x4000;
                    e->flagsA14 &= ~0x80000000;
                    e->timer9D8 = 180.0f;
                    if (!(e->flagsA14 & 0x10000000)) {
                        fn_8003BCFC(e);
                    }
                }
            }
            e->flagsA14 &= 0x1FFFFFFF;
            if (e->w94.b.kind == 6) {
                e->value9D2 = 0;
            }
            e->flags7A8 &= ~0x20;
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
}
