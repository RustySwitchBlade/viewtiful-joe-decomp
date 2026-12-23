/* An enemy's dash attack (fn_800722A0): fades in or out, moves by its rotated velocity, lays
   a trail when boosted, ends when it runs out of time or ground, and places its hit boxes or
   damage records along the dash. Its pool is 0x801FC630..0x801FC694. */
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
#define BOOSTED (GAME->flagsAA4 & 0x40000000)

/* The entity fields this file touches, by offset: an enemy's dash attack. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[4];
    u32 flags8C;
    u8 pad90[2];
    u8 state92;
    u8 pad93;
    u8 state94;
    u8 state95;
    u8 pad96[0xA4 - 0x96];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x174 - 0xAC];
    u32 flags174;
    u8 pad178[0x25C - 0x178];
    GameVec3 origin25C;
    u8 pad268[0x277 - 0x268];
    u8 alpha277;
    u8 pad278[0x2C0 - 0x278];
    u8 value2C0;
    u8 pad2C1[0x2D4 - 0x2C1];
    f32 referenceY;
    u8 pad2D8[0x2E0 - 0x2D8];
    f32 limit2E0;
    u8 pad2E4[0x2FC - 0x2E4];
    u32 flags2FC;
    u8 pad300[0x5A4 - 0x300];
    f32 value5A4;
    u8 pad5A8[0x796 - 0x5A8];
    u8 value796;
    u8 value797;
    u8 pad798[0x7AC - 0x798];
    GameVec3 velocity7AC;
    u8 pad7B8[0x7D0 - 0x7B8];
    u8 flag7D0;
    u8 pad7D1[0xFE0 - 0x7D1];
    struct Prop *objectFE0;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* The trail objects this attack spawns (fn_800C503C). */
typedef struct Prop {
    u8 pad0[0x7C];
    f32 spin7C;
    u8 pad80[0x98 - 0x80];
    f32 size98;
    u8 pad9C[0xB4 - 0x9C];
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 flags10C;
} Prop;

/* A hit record (fn_800FE970 / fn_800DD9A0). */
typedef struct {
    u8 pad0[0x3F];
    s8 power3F;
    u8 pad40[0x5C - 0x40];
    u32 flags5C;
} HitRecord;

extern u8 lbl_80219838[];
extern u8 lbl_80219870[];
extern u8 lbl_802198A8[];
extern u8 lbl_80219950[];

int fn_800E36CC(Actor *);
void fn_800F89C4(GameMatrix, GameVec3);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
Prop *fn_800C503C(s32, s32, u32, s32);
void fn_8019CAC0(Prop *);
int fn_80129E1C(Actor *, int, int);
void fn_800FE8C0(Actor *, int, int);
HitRecord *fn_800FE970(Actor *, Actor *, s32, GameVec3 *, f32, u32, s8);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
HitRecord *fn_800DD9A0(Actor *, const void *);


/* A trail object's spin: the dash's x rotation, taken the short way round. */
#define SPIN(o)                                     \
    if (e->rotation.x < 0.0f) {                     \
        (o)->spin7C = -e->rotation.x;               \
    } else {                                        \
        (o)->spin7C = TAU - e->rotation.x;          \
    }                                               \
    WRAP((o)->spin7C)

/* A hit box along the dash, for the stronger hit of a 0x2F/0xD6 enemy and the plain one. */
#define HIT_STRONG(zz, flags, b, size, mul)                                       \
    v.z = zz;                                                                    \
    r = fn_800FE970(p, e, 0, &v, size, flags, b);                                \
    if (r != NULL) {                                                             \
        r->flags5C |= 0x10000;                                                   \
        if (e->state94 == 0x2F || e->state94 == 0xD6) {                          \
            r->power3F = r->power3F * mul;                                       \
        }                                                                        \
    }
#define HIT_PLAIN(zz, flags, b, size)                                             \
    v.z = zz;                                                                    \
    r = fn_800FE970(p, e, 0, &v, size, flags, b);                                \
    if (r != NULL) {                                                             \
        r->flags5C |= 0x10000;                                                   \
    }
#define DAMAGE(table)                                                            \
    r = fn_800DD9A0(e, table);                                                   \
    if (e->state94 != 0x2D && r != NULL) {                                       \
        r->power3F <<= 1;                                                        \
    }

/* An enemy's dash attack: fades in or out, moves by its rotated velocity, lays a trail of
   objects when boosted, ends when it runs out of time or ground, and places its hit boxes or
   damage records along the dash. */
void fn_800722A0(Actor *e) {
    GameMatrix mtx;
    GameVec3 v;
    Actor *p = PLAYER;
    f32 step = GAME->value52484;
    Prop *o;
    HitRecord *r;
    f32 dist;
    u32 flags;

    fn_800E36CC(e);
    if (BOOSTED && GAME->value52453 != 0) {
        e->flags8C |= 4;
        e->alpha277 = 0xFF;
        e->velocity7AC.z = 2.0f;
    } else {
        e->alpha277 -= 0x19;
        if (e->alpha277 <= 0x19) {
            e->flags8C &= ~4;
        }
        e->velocity7AC.z += 6.4f;
        if (e->velocity7AC.z > 180.0f) {
            e->velocity7AC.z = 180.0f;
        }
    }
    fn_800F89C4(mtx, e->rotation);
    PSMTXMultVec(mtx, &e->velocity7AC, &v);
    e->position.x += v.x;
    e->position.y += v.y;
    e->position.z += v.z;
    if (BOOSTED && GAME->value52453 != 0) {
        e->state92 = 1;
        e->valueA4 += step / 10.0f;
    } else {
        e->state92 = 0;
        e->valueA4 += step;
    }
    e->valueA8 += step;
    if (BOOSTED && GAME->value52453 != 0) {
        if (e->objectFE0 == NULL) {
            o = fn_800C503C(0x29F, 1, e->value84, 0);
            if (o != NULL) {
                o->flagsD0 |= 0x4000;
                o->flags10C = 0x01040100;
                o->valueB4 = 120.0f;
                if (e->state94 == 0x2F || e->state94 == 0xD6) {
                    o->size98 = 2.2f;
                } else {
                    o->size98 = 1.2f;
                }
                SPIN(o)
                o->valueD4 = -1;
            }
            e->objectFE0 = o;
        }
        if (e->valueA8 >= 3.5f) {
            o = fn_800C503C(0x2A0, 1, e->value84, 0);
            if (o != NULL) {
                o->flagsD0 |= 0x4000;
                o->valueB4 = 100.0f;
                o->flags10C = 0x01040100;
                SPIN(o)
                if (e->flag7D0 == 0) {
                    fn_80129E1C(e, 0, 0);
                }
                e->flag7D0 = (e->flag7D0 + 1) & 3;
            }
            e->valueA8 = 0.0f;
        }
    } else {
        if (e->objectFE0 != NULL) {
            fn_8019CAC0(e->objectFE0);
            e->objectFE0 = NULL;
        }
    }
    if (e->valueA4 >= 30.0f) {
        fn_800FE8C0(e, 3, 0);
    } else if (e->position.y >= e->limit2E0 || (e->flags174 & 0x20)) {
        fn_800FE8C0(e, 5, 0);
    } else if ((e->flags2FC & 0xFF000000) != 0x7F000000 && e->position.y <= e->referenceY + e->value5A4) {
        fn_800FE8C0(e, 5, 0);
    }
    if (e->state95 == 8) {
        if (e->state94 == 0x2F || e->state94 == 0xD6) {
            flags = 0x28032000;
        } else {
            flags = 0x08032000;
        }
        if (e->value2C0 == 0 || e->state94 == 0x2F || e->state94 == 0xD6) {
            if (e->flags8C & 4) {
                r = fn_800FE970(p, e, 0, NULL, 20.0f, flags, 0x14);
                if (r != NULL) {
                    r->flags5C |= 0x10000;
                    if (e->state94 == 0x2F || e->state94 == 0xD6) {
                        r->power3F <<= 1;
                    }
                }
            } else {
                dist = fn_800E90A4(&e->position, &e->origin25C);
                v.x = 0.0f;
                v.y = 0.0f;
                HIT_STRONG(-70.0f, flags, 0x14, 60.0f, 5)
                if (dist > 22500.0f) {
                    HIT_STRONG(-130.0f, flags, 0x14, 60.0f, 5)
                    HIT_STRONG(-190.0f, flags, 0x14, 60.0f, 5)
                }
                if (dist > 40000.0f) {
                    HIT_STRONG(-250.0f, flags, 0x14, 60.0f, 5)
                    HIT_STRONG(-310.0f, flags, 0x14, 60.0f, 5)
                }
            }
        } else {
            fn_800FE8C0(e, 3, 0);
        }
    } else {
        if (e->state94 == 0x2F || e->state94 == 0xD6) {
            if (e->flags8C & 4) {
                r = fn_800FE970(p, e, 0, NULL, 20.0f, 0x28032000, 0x64);
                if (r != NULL) {
                    r->flags5C |= 0x10000;
                }
            } else {
                dist = fn_800E90A4(&e->position, &e->origin25C);
                v.x = 0.0f;
                v.y = 0.0f;
                HIT_PLAIN(-70.0f, 0x28032000, 0x64, 60.0f)
                if (dist > 22500.0f) {
                    HIT_PLAIN(-130.0f, 0x28032000, 0x64, 60.0f)
                    HIT_PLAIN(-190.0f, 0x28032000, 0x64, 60.0f)
                }
                if (dist > 40000.0f) {
                    HIT_PLAIN(-250.0f, 0x28032000, 0x64, 60.0f)
                    HIT_PLAIN(-310.0f, 0x28032000, 0x64, 60.0f)
                }
            }
        }
        if (e->value797 == 0) {
            if (e->value796 != 0) {
                fn_800FE8C0(e, 3, 0);
            } else {
                if (e->flags8C & 4) {
                    DAMAGE(lbl_80219950)
                } else {
                    dist = fn_800E90A4(&e->position, &e->origin25C);
                    DAMAGE(lbl_80219838)
                    if (dist > 4900.0f) {
                        DAMAGE(lbl_80219870)
                    }
                    if (dist > 19600.0f) {
                        DAMAGE(lbl_802198A8)
                    }
                }
            }
        }
    }
}
