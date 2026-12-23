#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32AT(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U8AT(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define PTRAT(p, o) (*(void **)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x17C];
    u32 flags17C[2];
} FlagWords;

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x9C - 0x91];
    s16 timer, index;
    u8 padA0[4];
    f32 speedA4;
    u8 padA8[8];
    f32 cameraB0;
    u8 padB4[0xE0 - 0xB4];
    GameEntity *actorA;
    GameEntity *actorB;
    GameEntity *actorC;
    GameEntity *actorD;
    GameEntity *propF;
    GameEntity *propG;
    GameEntity *actorH;
    u8 padFC[0x198 - 0xFC];
    s32 fade;
} B1BCController;

s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
void fn_8018A744(void *e, int a);
s32 fn_8019CF9C(void *e);
s32 fn_80188E78(void *e, int a);
s32 fn_80192AA0(s32);
s32 fn_80192C20(s32);
void *fn_8009F844(s32);
void *fn_8011C894(s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s16, s16, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
int fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_8018A6A0(s32, s32, f32, f32, f32, f32, f32);
void fn_800A4308(void *);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8012A5D0(s32 index, f32);
void fn_8012A368(s32);
void fn_801920D0(s32, s32, s32);
s32 fn_8011825C(s32);
void fn_8000365C(s32);
void fn_800D8464(void *, s32 *);
s32 fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_8012A650(void);
s32 fn_800037B4(void);
void fn_800036DC(s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
s32 fn_80005378(s32, s32, f32);
void fn_800EA618(void *, GameEntity *, int);
void fn_800E7120(void *);
void fn_8018B3E4(s32, s32, s32, s32);
void fn_8018A220(s32, s32, s32, f32, f32, f32);
void fn_800E0E2C(void);
void fn_8017D8EC(s32, s32);

extern void *lbl_80338248;
extern const u8 lbl_80248110[];
extern const u8 lbl_8024811C[];
extern const u8 lbl_80248134[];
extern const u8 lbl_80248170[];
extern const u8 lbl_802481A0[];
extern const u8 lbl_80248200[];
extern const u8 lbl_8024820C[];
extern const u8 lbl_80248230[];
extern const u8 lbl_8024823C[];
extern const u8 lbl_80248278[];
extern const u8 lbl_80248290[];
extern const u8 lbl_8024829C[];
extern const u8 lbl_802482B4[];
extern const u8 lbl_802482C0[];
extern const u8 lbl_802482CC[];
extern const u8 lbl_802482D8[];

#define VOICE(n) fn_8000365C(fn_8011825C(n))
#define LIPSYNC(who, n) fn_800D8464(who, (s32 *)fn_8011825C(n))
#define NEXT() \
    e->timer = 0; \
    e->state++

#define CENTER_OVERLAY(bit) \
    { \
        u8 *overlay = (u8 *)lbl_80338248; \
        u8 *game = (u8 *)lbl_803381B0; \
        U32AT(overlay, 0) |= 1; \
        F32AT(overlay, 4) = (f32)(f64)(u32)(U32AT(game, 0xAC) >> 1); \
        F32AT(overlay, 8) = (f32)(f64)(u32)(U32AT(game, 0xB0) >> 1); \
        U32AT(game, 0xA98) |= (bit); \
    }

#define PART_SET(n) \
    obj = fn_8011C894(n); \
    U32AT(obj, 0x8C) |= 4
#define PART_CLEAR(n) \
    obj = fn_8011C894(n); \
    U32AT(obj, 0x8C) &= ~4

void fn_8017B1BC(B1BCController *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *a = e->actorA;
    GameRecord2C *record = lbl_803381B0->records18;
    GameEntity *b = e->actorB;
    GameEntity *c = e->actorC;
    GameEntity *d = e->actorD;
    GameEntity *f = e->propF;
    GameEntity *h = e->actorH;
    void *obj;
    void *ent;
    u8 *part;
    s16 i;

    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0: {
        GameEntity *g;
        a = fn_8009F3C4(-1, 0x707, 6, 0, 0xFF, 2.35f, 850.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->actorA = a;
        b = fn_8009F3C4(-1, 0x707, 7, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->actorB = b;
        c = fn_8009F3C4(-1, 0x707, fn_80192AA0(0), fn_80192C20(0), 0xFF, 0.0f, 500.0f, 800.0f, -200.0f, 0x202, 0xFF, 0);
        e->actorC = c;
        d = fn_8009F3C4(-1, 0x707, 0x85, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->actorD = d;
        f = (GameEntity *)fn_800F47C8(0.0f, -1, 7, 8, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0);
        e->propF = f;
        g = (GameEntity *)fn_800F47C8(0.0f, -1, 7, 0xEC, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0);
        e->propG = g;
        h = fn_8009F3C4(-1, 0x707, 0x7C, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->actorH = h;
        fn_8018A344(1, 3);
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(7, 3, 6);
        fn_8009FEC0(0x84, 3, 6);
        fn_8009FEC0(0xDE, 3, 6);
        fn_8009FEC0(0xDF, 3, 6);
        fn_8009FEC0(0x85, 3, 6);
        fn_8009FEC0(8, 4, 6);
        fn_8009FEC0(0xB3, 4, 6);
        fn_8009FEC0(0x89, 4, 6);
        fn_8009FEC0(0xDC, 4, 6);
        fn_8009FEC0(1, 4, 6);
        {
            u32 flags = U32AT(lbl_803381B0, 0xA70);
            flags &= ~0x80u;
            flags &= ~0x8u;
            flags |= 0x2000;
            U32AT(lbl_803381B0, 0xA70) = flags;
        }
        fn_8018A6A0((s32)player, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        fn_800A4308(player);
        U32AT(player, 0x8C) |= 0x40;
        fn_800F93A4(player, 0xA3, 0, 1, 0);
        U32AT(player, 0x17C) = ((((U32AT(player, 0x17C) & ~0x1000000) | 0x800000) & ~0x600000) | 0x100000) & ~0x80000;
        fn_8018A6A0((s32)a, 1, 850.0f, 0.0f, 0.0f, 0.0f, 10.0f);
        U32AT(a, 0x8C) &= ~6;
        ent = a;
        S16AT(ent, 0x9D2) = 1;
        part = PTRAT(ent, 0xB28);
        U32AT(part, 0x8C) &= ~6;
        S16AT(part, 0x2CA) = 10;
        F32AT(part, 0x7C) = 10.0f;
        F32AT(part, 0x78) = 10.0f;
        F32AT(part, 0x80) = 10.0f;
        fn_8018A6A0((s32)b, 1, 0.0f, 0.0f, 0.0f, 0.0f, 10.0f);
        U32AT(b, 0x8C) &= ~6;
        fn_8018A6A0((s32)c, 1, 500.0f, 800.0f, -200.0f, 0.0f, 1.0f);
        U32AT(c, 0x17C) = ((U32AT(c, 0x17C) & ~0x4000000) | 0x9000000) & ~0x800000;
        fn_800EA618((u8 *)g + 0x250, c, -1);
        U32AT(g, 0x8C) |= 0x40;
        fn_8018A6A0((s32)d, 1, 0.0f, 0.0f, 0.0f, 0.0f, 10.0f);
        {
            u32 flags = U32AT(d, 0x17C);
            flags &= ~0x78000u;
            flags &= ~0x10000000u;
            U32AT(d, 0x17C) = flags;
        }
        U32AT(d, 0x8C) &= ~6;
        fn_8018A6A0((s32)h, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        U32AT(h, 0x178) |= 0x80000;
        fn_800EA618((u8 *)h + 0x250, d, 4);
        U32AT(f, 0x8C) = (U32AT(f, 0x8C) & ~6) | 0x40;
        U32AT(f, 0x17C) &= ~0x78000000;
        fn_800EA618((u8 *)f + 0x250, player, 0);
        F32AT(f, 0x64) = -20.0f;
        e->cameraB0 = -1.57079637f;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 230.0f, 0.0f, -0.27f, e->cameraB0, 1670.0f);
        fn_8012A368(1);
        if (PTRAT(player, 0xB28) != NULL) {
            F32AT(PTRAT(player, 0xB28), 0x104) = 0.1f;
        }
        NEXT();
        break;
    }
    case 1:
        e->cameraB0 += 0.0298451316f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(0.0f, 230.0f, 0.0f, -0.27f, e->cameraB0, 1670.0f);
        if (e->cameraB0 > 4.71238899f) {
            e->cameraB0 = -1.57079637f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 100.0f, 0.0f, 0.22f, e->cameraB0, 270.0f);
            record->value18 = -1.57079637f;
            e->timer = 0;
            e->speedA4 = 0.01f;
            e->state++;
        }
        break;
    case 2:
        e->cameraB0 += 0.0298451316f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(0.0f, 100.0f, 0.0f, 0.22f, e->cameraB0, 270.0f);
        e->speedA4 += 0.001f;
        if (e->speedA4 > 0.5f) {
            e->speedA4 = 0.5f;
        }
        {
            u8 *game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1BFC) = e->speedA4;
            F32AT(game, 0x1C00) = e->speedA4;
        }
        if (e->cameraB0 > 1.57079637f) {
            U32AT(a, 0x8C) |= 6;
            part = PTRAT(a, 0xB28);
            U32AT(part, 0x8C) |= 6;
            U32AT(c, 0x8C) |= 6;
            fn_8012A5D0(1, 1.779f);
            LIPSYNC(c, 0xC);
            fn_801920D0(1, (s32)lbl_80248110, 0);
            fn_800E348C((s32)c, 4, 0, 1, 0);
            NEXT();
        }
        break;
    case 3:
        e->cameraB0 += 0.0298451316f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(0.0f, 100.0f, 0.0f, 0.22f, e->cameraB0, 270.0f);
        e->speedA4 += 0.001f;
        if (e->speedA4 > 0.5f) {
            e->speedA4 = 0.5f;
        }
        {
            u8 *game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1BFC) = e->speedA4;
            F32AT(game, 0x1C00) = e->speedA4;
        }
        if (e->cameraB0 > 4.71238899f) {
            NEXT();
        }
        break;
    case 4:
        if (fn_8012A650() != 0) {
            fn_800F93A4(player, 0xA4, 0, 0, 0);
            VOICE(0x30);
            record->value18 = 2.15f;
            NEXT();
        }
        break;
    case 5:
        if (!(U32AT(player, 0x174) & 0x20000)) {
            fn_800F93A4(player, 0xA5, 0, 1, 0);
            VOICE(0x32);
            record->value18 = -0.91f;
            NEXT();
        }
        break;
    case 6:
        if (e->timer++ > 0x8C) {
            CENTER_OVERLAY(0x100)
            NEXT();
        }
        break;
    case 7:
        if (e->timer++ > 0x3C) {
            U32AT(lbl_803381B0, 0xA98) &= ~0x100;
            fn_8012A5D0(2, 6.819f);
            LIPSYNC(player, 8);
            fn_801920D0(2, (s32)lbl_8024811C, 0);
            fn_800F93A4(player, 0xA6, 0, 0, 0);
            VOICE(0x34);
            record->value18 = 2.15f;
            NEXT();
        }
        break;
    case 8:
        if (fn_8012A650() != 0) {
            fn_800F93A4(player, 0xA5, 0, 1, 0);
            VOICE(0x36);
            record->value18 = -0.91f;
            fn_800F93A4(a, 0xFB, 0, 0, 0);
            e->timer = 0;
            e->state = 0x14;
        }
        break;
    case 0x14:
        if (e->timer++ > 0x4D) {
            CENTER_OVERLAY(0x100)
            NEXT();
        }
        break;
    case 0x15:
        if (e->timer++ > 0x1D) {
            U32AT(lbl_803381B0, 0xA98) &= ~0x100;
            fn_8012A5D0(3, 19.462f);
            LIPSYNC(a, 0xA);
            fn_801920D0(5, (s32)lbl_80248134, 0);
            fn_800F93A4(a, 0xAC, 0, 0, 0);
            VOICE(0x38);
            F32AT(a, 0x70) = 0.0f;
            record->value18 = -0.91f;
            U32AT(a, 0x17C) = (((U32AT(a, 0x17C) & ~0x1000000) | 0x800000) & ~0x400000) | 0x200000;
            fn_8017D8EC((s32)e, 0);
            NEXT();
        }
        break;
    case 0x16:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(4, 12.99f);
            LIPSYNC(player, 0xE);
            fn_801920D0(4, (s32)lbl_80248170, 0);
            fn_800F93A4(player, 0xA7, 0, 0, 0);
            VOICE(0x3A);
            record->value18 = 2.15f;
            fn_8017D8EC((s32)e, 1);
            NEXT();
        }
        break;
    case 0x17:
        if (S32AT(lbl_803381B0, 0x52504) == 10) {
            fn_800F93A4(a, 0xAD, 0, 0, 0);
        }
        if (fn_8012A650() != 0) {
            fn_8012A5D0(5, 39.266f);
            LIPSYNC(a, 0x10);
            fn_801920D0(8, (s32)lbl_802481A0, 0);
            VOICE(0x3C);
            record->value18 = -0.91f;
            PART_CLEAR(0x34);
            PART_CLEAR(0x25);
            PART_CLEAR(0x16);
            F32AT(c, 0x60) = 340.0f;
            F32AT(c, 0x64) = 800.0f;
            F32AT(c, 0x68) = -240.0f;
            NEXT();
        }
        break;
    case 0x18:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(6, 1.688f);
            LIPSYNC(player, 0x14);
            fn_801920D0(1, (s32)lbl_80248200, 0);
            fn_800F93A4(player, 0xA8, 0, 0, 0);
            VOICE(0x3E);
            record->value18 = 2.15f;
            PART_SET(0x34);
            PART_SET(0x25);
            PART_SET(0x16);
            NEXT();
        }
        break;
    case 0x19:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(7, 20.283f);
            LIPSYNC(a, 0x16);
            fn_801920D0(3, (s32)lbl_8024820C, 0);
            fn_800F93A4(a, 0xAE, 0, 0, 0);
            VOICE(0x40);
            record->value18 = -0.91f;
            fn_800E348C((s32)c, 7, 0, 1, 0);
            NEXT();
        }
        break;
    case 0x1A:
        if (e->timer++ > 0x384) {
            VOICE(0x42);
            F32AT(c, 0x60) = 450.0f;
            F32AT(c, 0x64) = 800.0f;
            F32AT(c, 0x68) = -250.0f;
            F32AT(c, 0x70) = 1.0f;
            NEXT();
        }
        break;
    case 0x1B:
        if (fn_800037B4() != 0 && fn_8012A650() != 0) {
            VOICE(0x44);
            fn_800E348C((s32)c, 0x10, 0, 0, 0);
            record->value18 = 0.86f;
            F32AT(c, 0x60) = 450.0f;
            F32AT(c, 0x64) = 800.0f;
            F32AT(c, 0x68) = -250.0f;
            F32AT(c, 0x70) = 0.0f;
            NEXT();
        }
        break;
    case 0x1C:
        if (e->timer++ > 0x5A) {
            VOICE(0x3E);
            fn_800F93A4(player, 0xFE, 0, 0, 0);
            record->value18 = 2.15f;
            NEXT();
        }
        break;
    case 0x1D:
        if (e->timer == 0x3C) {
            fn_800E348C((s32)c, 5, 0, 0, 0);
        }
        if (e->timer++ > 0x5A) {
            fn_8012A5D0(9, 4.196f);
            LIPSYNC(c, 0x12);
            fn_801920D0(1, (s32)lbl_80248230, 0);
            VOICE(0x44);
            record->value18 = 0.86f;
            NEXT();
        }
        break;
    case 0x1E:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(0xA, 24.637f);
            LIPSYNC(a, 0x1C);
            fn_801920D0(5, (s32)lbl_8024823C, 0);
            VOICE(0x48);
            record->value18 = -0.91f;
            F32AT(c, 0x60) = 340.0f;
            F32AT(c, 0x64) = 800.0f;
            F32AT(c, 0x68) = -240.0f;
            F32AT(c, 0x70) = 1.0f;
            fn_800F93A4(a, 0xAF, 0, 0, 0);
            fn_800E348C((s32)c, 7, 0, 1, 0);
            e->timer = 0;
            e->state = 0x28;
        }
        break;
    case 0x28:
        fn_800036DC(0);
        if (fn_8012A650() != 0) {
            PART_CLEAR(0x16);
            PART_CLEAR(0x25);
            PART_CLEAR(0x1F);
            PART_CLEAR(0x19);
            VOICE(0x48);
            fn_800F93A4(b, 0xFF, 0, 1, 0x1E);
            fn_800F93A4(a, 0xFF, 0, 1, 0x1E);
            record->value18 = -0.94f;
            U32AT(b, 0x8C) |= 2;
            NEXT();
        }
        break;
    case 0x29:
        if (e->timer++ > 0xA0) {
            fn_800F93A4(player, 0xA8, 0, 0, 0);
            VOICE(0x4A);
            F32AT(a, 0x60) = 850.0f;
            F32AT(a, 0x64) = 0.0f;
            F32AT(a, 0x68) = 0.0f;
            F32AT(a, 0x70) = 0.0f;
            F32AT(b, 0x60) = 850.0f;
            F32AT(b, 0x64) = 0.0f;
            F32AT(b, 0x68) = 0.0f;
            F32AT(b, 0x70) = 0.0f;
            U32AT(b, 0x8C) |= 6;
            U32AT(b, 0x178) |= 0x1000000;
            for (i = 0; i < 2; i++) {
                ((FlagWords *)b)->flags17C[i] = 0;
            }
            U32AT(a, 0x17C) &= ~0x15800000;
            U32AT(b, 0x17C) = (((U32AT(b, 0x17C) & ~0x2000000) | 0x5000000) & ~0x800000) | 0x400000;
            {
                ent = fn_8009F844(0x6C);
                if (ent != NULL) {
                    U32AT(ent, 0x8C) &= ~6;
                }
                ent = fn_8009F844(0x6D);
                if (ent != NULL) {
                    U32AT(ent, 0x8C) &= ~6;
                }
            }
            U32AT(lbl_803381B0, 0xA98) |= 0x100000;
            NEXT();
        }
        break;
    case 0x2A:
        if (e->timer++ > 0x3C) {
            VOICE(0x4C);
            {
                u8 *game = (u8 *)lbl_803381B0;
                U32AT(a, 0x17C) &= ~0x0A600000;
                U32AT(b, 0x17C) = (((U32AT(b, 0x17C) & ~0x100000) | 0x280000) & ~0x40000) | 0x20000;
                U32AT(game, 0xA98) |= 0x100000;
            }
            NEXT();
        }
        break;
    case 0x2B:
        if (e->timer++ > 0x3C) {
            VOICE(0x4E);
            {
                u8 *game = (u8 *)lbl_803381B0;
                {
                    u32 flags = U32AT(a, 0x17C);
                    flags &= ~0x40000000u;
                    flags &= ~0x18000000u;
                    U32AT(a, 0x17C) = flags;
                }
                U32AT(b, 0x17C) |= 0x78000000;
                U32AT(a, 0x178) |= 0x1000000;
                U32AT(game, 0xA98) |= 0x100000;
            }
            NEXT();
        }
        break;
    case 0x2C:
        if (e->timer++ > 0x3C) {
            F32AT(a, 0x60) = 1380.0f;
            F32AT(a, 0x64) = 0.0f;
            F32AT(a, 0x68) = 0.0f;
            F32AT(b, 0x60) = 1380.0f;
            F32AT(b, 0x64) = 0.0f;
            F32AT(b, 0x68) = 0.0f;
            fn_800F93A4(a, 0xB0, 0, 0, 0);
            fn_800F93A4(b, 0xB0, 0, 0, 0);
            VOICE(0x52);
            NEXT();
        }
        break;
    case 0x2D:
        if (!(U32AT(b, 0x174) & 0x20000)) {
            fn_800F93A4(a, 0xB1, 0, 0x10, 0);
            fn_800F93A4(b, 0xB1, 0, 0x10, 0);
            F32AT(a, 0x64) = 28.5f;
            F32AT(b, 0x64) = 28.5f;
            e->timer = 0;
            e->state = 0x3C;
        }
        break;
    case 0x3C:
        if (fn_800037B4() != 0) {
            VOICE(0x54);
            PART_SET(0x16);
            PART_SET(0x25);
            PART_SET(0x1F);
            PART_SET(0x19);
            F32AT(a, 0x60) = 1380.0f;
            F32AT(a, 0x64) = 2390.0f;
            F32AT(a, 0x68) = 0.0f;
            F32AT(b, 0x60) = 1380.0f;
            F32AT(b, 0x64) = 2390.0f;
            F32AT(b, 0x68) = 0.0f;
            NEXT();
        }
        break;
    case 0x3D:
        if (e->timer++ > 0x3C) {
            {
                u8 *overlay = (u8 *)lbl_80338248;
                u8 *game = (u8 *)lbl_803381B0;
                U32AT(overlay, 0) |= 1;
                F32AT(overlay, 4) = (f32)(f64)(u32)(U32AT(game, 0xAC) >> 1);
                F32AT(overlay, 8) = (f32)(f64)(u32)(U32AT(game, 0xB0) >> 1);
                {
                    u32 flags = U32AT(game, 0xA98);
                    flags |= 0x500;
                    flags |= 0x100000;
                    U32AT(game, 0xA98) = flags;
                }
            }
            fn_800E28FC(0x14000000, -1, 0, 0x3C, 0);
            fn_8018B3E4(0x486, 0xC8, 0, 0);
            U32AT(a, 0x8C) &= ~4;
            {
                ent = fn_8009F844(0x6C);
                if (ent != NULL) {
                    U32AT(ent, 0x8C) |= 6;
                }
                ent = fn_8009F844(0x6D);
                if (ent != NULL) {
                    U32AT(ent, 0x8C) |= 6;
                }
            }
            U32AT(b, 0x17C) = (((((((U32AT(b, 0x17C) & ~0x2000000) | 0xFD000000) & ~0x800000) | 0x600000) & ~0x100000) | 0x80000) & ~0x40000) | 0x20000;
            U32AT(b, 0x178) &= ~0x1000000;
            NEXT();
        }
        break;
    case 0x3E:
        if (e->timer++ > 0xC8) {
            {
                u32 flags = U32AT(lbl_803381B0, 0xA98);
                flags &= ~0x400u;
                flags &= ~0x100u;
                U32AT(lbl_803381B0, 0xA98) = flags;
            }
            VOICE(0x46);
            fn_800F93A4(b, 0xFC, 0, 0, 0);
            fn_800E28FC(0x14000000, -1, 0, 0x3C, 0);
            F32AT(b, 0x60) = 1380.0f;
            F32AT(b, 0x64) = 500.0f;
            F32AT(b, 0x68) = 0.0f;
            F32AT(c, 0x60) = 438.0f;
            F32AT(c, 0x64) = 1400.0f;
            F32AT(c, 0x68) = -272.0f;
            F32AT(c, 0x70) = 0.0f;
            NEXT();
        }
        break;
    case 0x3F:
        if (e->timer == 0) {
            for (i = 0; i < 60; i++) {
                fn_800E7120(PTRAT(b, 0xB28));
                fn_800E7120(PTRAT(b, 0xB2C));
            }
        }
        if (e->timer++ > 0x78) {
            fn_8012A5D0(0xB, 10.616f);
            LIPSYNC(b, 0x22);
            fn_801920D0(2, (s32)lbl_80248278, 0);
            fn_800F93A4(b, 0xB2, 0, 0, 0x14);
            NEXT();
        }
        break;
    case 0x40:
        if (fn_8012A650() != 0) {
            fn_800E348C((s32)c, 6, 0, 1, 0);
            VOICE(0x56);
            record->value18 = 1.76f;
            c->transform.position.x = 438.0f;
            c->transform.position.y = 1420.0f;
            c->transform.position.z = -272.0f;
            c->transform.rotation.y = 0.33f;
            CENTER_OVERLAY(0x100)
            NEXT();
        }
        break;
    case 0x41:
        fn_800036DC(0);
        if (e->timer++ > 0x1E) {
            fn_800F93A4(player, 0xA9, 0, 0, 0);
            VOICE(0x56);
            U32AT(player, 0x178) |= 0x2000000;
            F32AT(player, 0x60) = 0.0f;
            F32AT(player, 0x64) = 0.0f;
            F32AT(player, 0x68) = 0.0f;
            F32AT(player, 0x6C) = 0.0f;
            F32AT(player, 0x70) = 0.0f;
            F32AT(player, 0x74) = 0.0f;
            fn_800EA618((u8 *)f + 0x250, player, 0x10);
            F32AT(f, 0x60) = 31.0f;
            F32AT(f, 0x64) = -30.0f;
            F32AT(f, 0x68) = -5.0f;
            F32AT(f, 0x6C) = -0.26f;
            F32AT(f, 0x70) = 1.41f;
            F32AT(f, 0x74) = 0.0f;
            LIPSYNC(c, 0x1E);
            NEXT();
        }
        break;
    case 0x42:
        if (!(U32AT(player, 0x174) & 0x20000)) {
            U32AT(lbl_803381B0, 0xA98) &= ~0x100;
            VOICE(0x58);
            fn_800F93A4(player, 0xAA, 0, 0x80, 0);
            U32AT(f, 0x8C) |= 6;
            F32AT(c, 0x60) = 438.0f;
            F32AT(c, 0x64) = 1420.0f;
            F32AT(c, 0x68) = -272.0f;
            F32AT(c, 0x70) = 0.4f;
            NEXT();
        }
        break;
    case 0x43:
        if (e->timer == 0x64) {
            fn_800F93A4(player, 0xAA, 0, 0, 0);
        }
        if (e->timer++ > 0x78) {
            fn_8012A5D0(0xC, 3.921f);
            LIPSYNC(player, 0x20);
            fn_801920D0(1, (s32)lbl_80248290, 0);
            NEXT();
        }
        break;
    case 0x44:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(0x25, 4.566f);
            LIPSYNC(player, 0x26);
            fn_801920D0(1, (s32)lbl_802482B4, 0);
            NEXT();
        }
        break;
    case 0x45:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(0x26, 4.23700047f);
            LIPSYNC(player, 0x2A);
            fn_801920D0(1, (s32)lbl_802482C0, 0);
            NEXT();
        }
        break;
    case 0x46:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(0xD, 9.604f);
            LIPSYNC(b, 0x28);
            fn_801920D0(2, (s32)lbl_8024829C, 0);
            fn_800F93A4(b, 0xB3, 0, 0, 0);
            VOICE(0x5A);
            record->value18 = -0.6f;
            F32AT(player, 0x60) = 0.0f;
            F32AT(player, 0x64) = 40.0f;
            F32AT(player, 0x68) = 108.0f;
            F32AT(player, 0x70) = 0.0f;
            F32AT(c, 0x60) = 438.0f;
            F32AT(c, 0x64) = 1420.0f;
            F32AT(c, 0x68) = -297.0f;
            F32AT(c, 0x70) = 0.0f;
            PART_CLEAR(8);
            PART_CLEAR(9);
            PART_CLEAR(0xA);
            PART_CLEAR(0xB);
            PART_CLEAR(0xC);
            PART_CLEAR(0xD);
            PART_CLEAR(0xE);
            PART_CLEAR(0xF);
            PART_CLEAR(0x10);
            e->timer = 0;
            e->state = 0x50;
        }
        break;
    case 0x50:
        if ((f32)e->timer++ >= 420.0f) {
            F32AT(b, 0x60) += 20.0f;
            F32AT(b, 0x68) += 5.0f;
            F32AT(b, 0x64) += 5.0f;
        }
        if (fn_8012A650() != 0) {
            fn_8017D8EC((s32)e, 0);
            record->value18 = 2.44f;
            F32AT(player, 0x60) = 592.0f;
            F32AT(player, 0x64) = 1395.0f;
            F32AT(player, 0x68) = -320.0f;
            F32AT(player, 0x6C) = 0.0f;
            F32AT(player, 0x70) = 2.0f;
            F32AT(player, 0x74) = 0.0f;
            fn_800EA618((u8 *)f + 0x250, NULL, -2);
            F32AT(f, 0x60) = 586.0f;
            F32AT(f, 0x64) = 1375.0f;
            F32AT(f, 0x68) = -324.0f;
            F32AT(f, 0x70) = 1.8f;
            F32AT(f, 0x6C) = 0.0f;
            F32AT(f, 0x74) = 0.0f;
            F32AT(c, 0x60) = 438.0f;
            F32AT(c, 0x64) = 1420.0f;
            F32AT(c, 0x68) = -297.0f;
            F32AT(c, 0x70) = 0.63f;
            PART_SET(8);
            PART_SET(9);
            PART_SET(0xA);
            PART_SET(0xB);
            PART_SET(0xC);
            PART_SET(0xD);
            PART_SET(0xE);
            PART_SET(0xF);
            PART_SET(0x10);
            VOICE(0x5C);
            NEXT();
        }
        break;
    case 0x51:
        if (fn_80188E78(e, 6) != 0) {
            fn_8012A5D0(0x27, 1.603f);
            fn_801920D0(1, (s32)lbl_802482CC, 0);
            fn_800F93A4(player, 0xAB, 0, 0x800, 0);
            record->value18 = 2.44f;
            U32AT(player, 0x17C) = ((U32AT(player, 0x17C) & ~0x1800000) | 0x600000) & ~0x180000;
            CENTER_OVERLAY(0x100)
            fn_8017D8EC((s32)e, 1);
            NEXT();
        }
        break;
    case 0x52:
        if (fn_8012A650() != 0) {
            NEXT();
        }
        break;
    case 0x53:
        if (e->timer++ > 0xF) {
            U32AT(d, 0x8C) |= 6;
            U32AT(h, 0x8C) |= 4;
            fn_800A4308(d);
            fn_800F93A4(d, 0x100, 0, 0x1000, 0);
            NEXT();
        }
        break;
    case 0x54:
        if (e->timer == 0x1E) {
            fn_80005378(2, 0x1E, 10.0f);
            CENTER_OVERLAY(0x400)
        }
        if (e->timer++ > 0x4B) {
            {
                u32 flags = U32AT(lbl_803381B0, 0xA98);
                flags &= ~0x400u;
                flags &= ~0x100u;
                U32AT(lbl_803381B0, 0xA98) = flags;
            }
            fn_8012A5D0(0xC, 2.5f);
            VOICE(0x62);
            fn_800E348C((s32)c, 0x11, 0, 0, 0);
            fn_801920D0(1, (s32)lbl_802482D8, 0);
            record->value18 = 1.76f;
            LIPSYNC(c, 0x18);
            F32AT(c, 0x60) = 438.0f;
            F32AT(c, 0x64) = 1400.0f;
            F32AT(c, 0x68) = -272.0f;
            F32AT(c, 0x70) = 0.0f;
            F32AT(b, 0x60) = 4019.0f;
            F32AT(b, 0x64) = 2604.0f;
            F32AT(b, 0x68) = 0.0f;
            F32AT(b, 0x70) = -1.09f;
            U32AT(player, 0x8C) &= ~4;
            NEXT();
        }
        break;
    case 0x55:
        if (fn_8012A650() != 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(661.99f, 1265.0f, -223.4f, 0.37f, 4.89f, 480.0f);
            record->value18 = -1.57079637f;
            U32AT(player, 0x8C) |= 4;
            F32AT(b, 0x60) = 4019.0f;
            F32AT(b, 0x64) = 2604.0f;
            F32AT(b, 0x68) = 0.0f;
            F32AT(b, 0x70) = -1.09f;
            fn_800F93A4(b, 0xFD, 0, 0, 0);
            F32AT(player, 0x60) = 0.0f;
            F32AT(player, 0x64) = 0.0f;
            F32AT(player, 0x68) = 0.0f;
            F32AT(player, 0x70) = 0.0f;
            fn_800F93A4(player, 0, 0, 1, 0);
            fn_800EA618((u8 *)player + 0x250, f, -1);
            F32AT(f, 0x60) = 1228.0f;
            F32AT(f, 0x64) = 1228.0f;
            F32AT(f, 0x68) = -259.0f;
            F32AT(f, 0x70) = 1.57079637f;
            fn_800EA618((u8 *)f + 0x250, NULL, -2);
            F32AT(d, 0x60) = 490.0f;
            F32AT(d, 0x64) = 2175.0f;
            F32AT(d, 0x68) = -982.0f;
            F32AT(d, 0x6C) = 1.57079637f;
            F32AT(d, 0x70) = 1.57079637f;
            fn_800F93A4(d, 0x5B, 0, 1, 0);
            NEXT();
        }
        break;
    case 0x56:
        F32AT(b, 0x60) += 10.0f;
        F32AT(b, 0x64) += 5.0f;
        F32AT(f, 0x60) += 20.0f;
        F32AT(f, 0x64) += 10.0f;
        F32AT(d, 0x60) += 20.0f;
        F32AT(d, 0x64) += 10.0f;
        if (e->timer++ > 0x3C) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x78, 0);
            NEXT();
        }
        break;
    case 0x57:
        F32AT(b, 0x60) += 10.0f;
        F32AT(b, 0x64) += 5.0f;
        F32AT(f, 0x60) += 20.0f;
        F32AT(f, 0x64) += 10.0f;
        F32AT(d, 0x60) += 20.0f;
        F32AT(d, 0x64) += 10.0f;
        if (fn_800E2A20(e->fade) != 0) {
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        e->state++;
        break;
    case 0x65:
        if (fn_8018AF60(e, 0) != 0) {
            break;
        }
        e->state = 0x6E;
    case 0x6E:
        fn_800E28FC(0x4000000, 0xFF, 0xFF, 1, 0);
        U8AT(lbl_803381B0, 0x15D) = 4;
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        fn_800E0E2C();
        fn_8018A220(6, 1, 0, 0.0f, 0.0f, 0.0f);
        break;
    }
}
