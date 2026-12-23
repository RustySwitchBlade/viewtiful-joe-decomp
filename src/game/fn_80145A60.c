/* A stage's scenery script (fn_80145A60): spawns the stage's set pieces on entry, then runs
   the conveyor belts, lights and camera cues while the stage plays. Its pool is
   0x80207E50..0x80207EFC. */
#include "game.h"

#define PI 3.1415927f

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xFC - 0x91];
    struct Obj *objFC;
    struct Obj *obj100;
    struct Obj *obj104;
    struct Obj *obj108;
} Ctl;

/* The fields of the spawned objects and the player this file touches, by offset. */
typedef struct Obj {
    u8 pad0[0x6C];
    f32 rotationX;
    u8 pad70[0x8C - 0x70];
    u32 flags8C;
    u8 kind90;
    u8 pad91[0x9E - 0x91];
    s16 value9E;
    u8 padA0[0x178 - 0xA0];
    u32 flags178;
    u8 pad17C[0x190 - 0x17C];
    f32 value190;
    u8 pad194[0x1A0 - 0x194];
    f32 value1A0;
    u8 pad1A4[4];
    f32 value1A8;
    u8 pad1AC[0x250 - 0x1AC];
    u32 unk250;
    u8 pad254[0x2C4 - 0x254];
    u32 flags2C4;
    u8 pad2C8[0x804 - 0x2C8];
    u32 flags804;
    u8 pad808[0x9F0 - 0x808];
    f32 value9F0;
    u8 pad9F4[0xA14 - 0x9F4];
    u32 flagsA14;
} Obj;
#define PLAYER ((Obj *)&lbl_802C6280)

/* The 0x7C8-byte props of the stage (Game+0xC, count at Game+0x40). */
typedef struct {
    u8 pad0[0xA4];
    f32 valueA4;
    u8 padA8[0x178 - 0xA8];
    u32 flags178;
    u8 pad17C[0x27C - 0x17C];
    f32 mtx27C[3][4];
    u8 pad2AC[0x7B8 - 0x2AC];
    u16 type7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Prop;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xC];
    Prop *propsC;
    u8 pad10[0x40 - 0x10];
    u32 propCount40;
    u8 pad44[0x118 - 0x44];
    u32 flags118;
    u8 pad11C[0x12C - 0x11C];
    u32 flags12C;
    u8 pad130[0xA88 - 0x130];
    u32 flagsA88;
    u32 flagsA8C;
    s32 flagsA90;
    u8 padA94[0xAB0 - 0xA94];
    u32 flagsAB0;
    u8 padAB4[0xC8C - 0xAB4];
    s8 kindC8C;
    u8 padC8D[0x19EC - 0xC8D];
    f32 value19EC;
    u8 pad19F0[0x52424 - 0x19F0];
    f32 value52424;
    u8 pad52428[0x524C0 - 0x52428];
    GameVec3 base524C0;
    GameVec3 base524CC;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)
#define GAME lbl_803381B0
#define GW GAME_WORDS

void fn_8019CF9C(void *);
Obj *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
Obj *fn_800F47C8(int a, int b, int c, int d, f32 x, int e, f32 y, f32 z, f32 w, int f, u8 group);
Obj *fn_8011C894(s32);
void fn_800EA618(void *, Obj *, int);
void fn_8018E5C4(s32, s32, s32);
void fn_800E9A04(s32, GameVec3 *, s32);
void PSMTXTrans(void *, f32, f32, f32);


/* A prop whose animation runs along one axis: advance, wrap at 1, and move its matrix. */
#define SLIDE(fast, slow, mtxx, mtxy)                                        \
    w->flags178 |= 0x10;                                                     \
    if (!(GW->flagsA90 & 0x20000000)) {                                      \
        w->valueA4 += step * fast;                                           \
    } else {                                                                 \
        w->valueA4 += step * slow;                                           \
    }                                                                        \
    if (w->valueA4 > 1.0f) {                                                 \
        w->valueA4 = 0.0f;                                                   \
    }                                                                        \
    PSMTXTrans(w->mtx27C, mtxx, mtxy, 1.0f);

#define ROLL(rate, mtxx, mtxy)                                               \
    w->flags178 |= 0x10;                                                     \
    w->valueA4 += step * rate;                                               \
    if (w->valueA4 > 1.0f) {                                                 \
        w->valueA4 = 0.0f;                                                   \
    }                                                                        \
    PSMTXTrans(w->mtx27C, mtxx, mtxy, 1.0f);

/* A stage's scenery script: spawns the stage's set pieces and effects on entry, then runs
   the conveyor belts, the lights and the camera cues while the stage plays. */
void fn_80145A60(Ctl *e) {
    GameVec3 v;
    Obj *p = PLAYER;
    f32 step = GAME->value52484;
    s32 kind = GW->kindC8C;
    s32 mode;
    Obj *o;
    Obj *a;
    Obj *b;
    Prop *w;
    Obj *q;

    mode = (kind == 4) ? 3 : 1;
    if (kind == 4) {
        if (GW->flags12C & 0x10000000) {
            fn_8019CF9C(e);
            return;
        }
    } else {
        if (GW->flags118 & 0x40) {
            fn_8019CF9C(e);
            return;
        }
    }
    switch (e->state90) {
    case 0:
        o = fn_8009F3C4(-1, 0x10140007, 0xA6, 1, 0.0f, 8, 0.0f, GW->base524C0.y + -4400.0f, GW->base524C0.z + 14674.0f, 0x1000202, 0xFF, 0);
        if (o != NULL) {
            o->flagsA14 |= 0x20000000;
            o->value9F0 = -3600.0f;
        }
        if (GW->kindC8C != 4) {
            fn_8009F3C4(-1, 0x10140007, 0xA3, 0, 0.0f, 9, 0.0f, GW->base524C0.y + -6430.0f, GW->base524C0.z + 17320.0f, 0x1000202, 0xFF, 0);
            b = fn_8011C894(0x234);
            if (b != NULL) {
                b->flags2C4 |= 0x00040000;
            }
            b = fn_8011C894(0x235);
            if (b != NULL) {
                b->flags2C4 |= 0x00040000;
            }
            b = fn_8011C894(0x236);
            if (b != NULL) {
                b->flags2C4 |= 0x00040000;
            }
            b = fn_8011C894(0x237);
            if (b != NULL) {
                b->flags2C4 |= 0x00040000;
            }
            fn_800F47C8(-1, 0x47, 0xC5, 0, 0.0f, 9, GW->base524C0.x + 3300.0f, GW->base524C0.y + -6330.0f, GW->base524C0.z + 13400.0f, 0x1000202, 0);
            a = fn_800F47C8(-1, 0x47, 0xCA, 0, -PI / 2, 9, GW->base524C0.x + 2507.0f, GW->base524C0.y + -5504.0f, GW->base524C0.z + 13978.0f, 0x1000202, 0);
            e->objFC = a;
            b = fn_800F47C8(-1, 0x47, 0xCB, 1, 0.0f, 9, 0.0f, 0.0f, 0.0f, 0x1000202, 0);
            e->obj100 = b;
            if (a != NULL && b != NULL) {
                fn_800EA618(&b->unk250, a, -1);
                b->flags178 |= 0x800;
                a->flags804 |= 0x40000000;
            }
            a = fn_800F47C8(-1, 0x47, 0xCA, 0, 0.0f, 9, GW->base524C0.x + 2641.0f, GW->base524C0.y + -5108.0f, GW->base524C0.z + 13405.0f, 0x1000202, 0);
            e->obj104 = a;
            b = fn_800F47C8(-1, 0x47, 0xCB, 1, 0.0f, 9, 0.0f, 0.0f, 0.0f, 0x1000202, 0);
            e->obj108 = b;
            if (a != NULL && b != NULL) {
                fn_800EA618(&b->unk250, a, -1);
                b->flags178 |= 0x800;
            }
            fn_800F47C8(-1, 0x40007, 0xC9, 0, 0.0f, 9, 0.0f, -6500.0f, 17100.0f, 0x202, 0);
            fn_800F47C8(-1, 0x40007, 0xC9, 0, 0.0f, 9, 0.0f, -6500.0f, 17500.0f, 0x202, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 10, 0.0f, -4800.0f, 18685.0f, 0x1000202, 0xFF, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 1, 0.0f, 10, 0.0f, -4800.0f, 19083.0f, 0x1000202, 0xFF, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 10, 0.0f, -4800.0f, 19474.0f, 0x1000202, 0xFF, 0);
            fn_8009F3C4(-1, 0x10140007, 0xA6, 3, 0.0f, 11, 0.0f, -5000.0f, 20384.0f, 0x1000202, 0xFF, 0);
            o = fn_8009F3C4(-1, 0x10140007, 0x86, 1, 0.0f, 11, 0.0f, -4700.0f, 20084.0f, 0x1000202, 0xFF, 0);
            if (o != NULL) {
                o->rotationX = -PI / 2;
                o->value1A8 = -PI / 2;
                o->value190 = -PI / 2;
            }
            o = fn_8009F3C4(-1, 0x10140007, 0x86, 0, 0.0f, 11, 0.0f, -4300.0f, 20682.0f, 0x1000202, 0xFF, 0);
            if (o != NULL) {
                o->rotationX = PI / 2;
                o->value1A8 = PI / 2;
                o->value190 = PI / 2;
            }
            fn_8009F3C4(-1, 0x6B707, 0xA8, 3, PI, 0xFF, 0.0f, -4100.0f, 19908.0f, 0x100201, 0xFF, 0);
        } else {
            fn_800F47C8(-1, 0x47, 0x9E, 0, 0.0f, 9, GW->base524CC.x + 3300.0f, GW->base524CC.y + -6330.0f, GW->base524CC.z + 13400.0f, 0x1000202, 0);
            a = fn_800F47C8(-1, 0x47, 0x9F, 0, -PI / 2, 9, GW->base524CC.x + 2507.0f, GW->base524CC.y + -5504.0f, GW->base524CC.z + 13978.0f, 0x1000202, 0);
            e->objFC = a;
            if (a != NULL) {
                a->value9E = 3;
                a->flags804 |= 0x40000000;
            }
            a = fn_800F47C8(-1, 0x47, 0x9F, 0, 0.0f, 9, GW->base524CC.x + 2641.0f, GW->base524CC.y + -5108.0f, GW->base524CC.z + 13405.0f, 0x1000202, 0);
            e->obj104 = a;
            if (a != NULL) {
                a->value9E = 3;
            }
            fn_8009F3C4(-1, 0x6B707, 0xA8, 3, PI, 0xFF, 0.0f, -4050.0f, 34485.0f, 0x100201, 0xFF, 0);
        }
        e->state90++;
        break;
    case 1:
        if (GW->flagsA90 >= 0) {
            fn_8018E5C4(mode, 0x11, 1);
        }
        if (!(GW->flagsA90 & 0x40000000)) {
            fn_8018E5C4(mode, 0x12, 1);
            if (GW->flagsAB0 & 0x00800000) {
                if (GW->value19EC < GW->value52424) {
                    GAME->flagsA98 |= 0x200;
                    q = e->objFC;
                    if (q != NULL) {
                        q->flags8C &= ~4;
                    }
                    q = e->obj100;
                    if (q != NULL) {
                        q->flags8C &= ~4;
                    }
                    q = e->obj104;
                    if (q != NULL) {
                        q->flags8C &= ~4;
                    }
                    q = e->obj108;
                    if (q != NULL) {
                        q->flags8C &= ~4;
                    }
                } else {
                    GAME->flagsA98 &= ~0x200;
                    q = e->objFC;
                    if (q != NULL) {
                        q->flags8C |= 4;
                    }
                    q = e->obj100;
                    if (q != NULL) {
                        q->flags8C |= 4;
                    }
                    q = e->obj104;
                    if (q != NULL) {
                        q->flags8C |= 4;
                    }
                    q = e->obj108;
                    if (q != NULL) {
                        q->flags8C |= 4;
                    }
                }
                fn_8018E5C4(mode, -1, 0);
                if (p->value1A0 <= GW->value52424 - 100.0f) {
                    GW->flagsA88 |= 0x02000000;
                }
            }
        }
        if (GW->flagsA90 & 0x40000000) {
            if (GW->kindC8C != 4) {
                if (!(GW->flagsA90 & 0x20000000) && !(GAME->flagsA70 & 0x08000000)) {
                    v.x = 0.0f;
                    v.y = 0.0f;
                    v.z = step * -4.0f;
                    fn_800E9A04(0xF, &v, 0);
                }
                fn_8018E5C4(mode, 0xF, 1);
            } else {
                fn_8018E5C4(mode, 0xF, 1);
                fn_8018E5C4(mode, 0x10, 3);
            }
        }
        if (GW->flagsA90 & 0x04000000) {
            if (!(GAME->flagsA70 & 0x08000000) && p->kind90 != 6) {
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = step * 4.0f;
                fn_800E9A04(0x10, &v, 0);
            }
            fn_8018E5C4(mode, 0x10, 1);
        }
        if (GW->kindC8C != 4) {
            for (w = GW->propsC; w < &GW->propsC[GW->propCount40]; w++) {
                switch (w->type7B8) {
                case 0x24D:
                case 0x24E:
                case 0x24F:
                case 0x250:
                case 0x251:
                    ROLL(0.02f, 0.0f, -w->valueA4)
                    break;
                case 0x258:
                case 0x259:
                    ROLL(0.01f, 0.0f, -w->valueA4)
                    break;
                case 0x24B:
                    SLIDE(0.02f, 0.002f, w->valueA4, 0.0f)
                    break;
                case 0x256:
                    SLIDE(0.01f, 0.001f, w->valueA4, 0.0f)
                    break;
                case 0x24C:
                    ROLL(0.02f, -w->valueA4, 0.0f)
                    break;
                case 0x257:
                    ROLL(0.01f, -w->valueA4, 0.0f)
                    break;
                }
            }
        } else {
            for (w = GW->propsC; w < &GW->propsC[GW->propCount40]; w++) {
                switch (w->type7B8) {
                case 0x25A:
                case 0x25B:
                case 0x25C:
                case 0x25D:
                case 0x25E:
                case 0x262:
                case 0x281:
                case 0x282:
                case 0x294:
                case 0x295:
                case 0x296:
                case 0x297:
                case 0x298:
                    ROLL(0.002f, 0.0f, -w->valueA4)
                    break;
                }
            }
        }
        break;
    }
}
