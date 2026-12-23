#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define PTRAT(p, o) (*(void **)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} ModelNode;

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x9C - 0x91];
    s16 timer, index;
    u8 padA0[4];
    f32 targetX, targetY, targetZ;
    u8 padB0[0xD8 - 0xB0];
    GameEntity *actor;
} E910Controller;

s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
void fn_8018A744(void *e, int a);
s32 fn_8019CF9C(void *e);
void fn_8018AB50(void *o, f32 x, f32 y, int a, f32 z);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s16, s16, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8018A6A0(s32, s32, f32, f32, f32, f32, f32);
GameEntity *fn_8019D610(u32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80005078(f32, f32, f32, f32, f32, f32);
void fn_8012A5D0(s32 index, f32);
void fn_8012A368(s32);
void fn_801920D0(s32, s32, s32);
s32 fn_8011825C(s32);
void fn_800D8464(void *, s32 *);
s32 fn_8012A650(void);
s32 fn_8012A200(int a);
void fn_8012A1C0(s32 index);
void fn_8012A0E4(s32 index, s32 id);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_8018996C(void *object, u32 index);
void fn_801894D8(s32);
void fn_80192640(void *, f32);
void fn_8018B3E4(s32, s32, s32, s32);
void fn_8018B500(s32, s32, s32);

extern const u8 lbl_80244148[];
extern const u8 lbl_80244160[];

#define NEXT() \
    e->timer = 0; \
    e->state++

#define FOLLOW(who) \
    { \
        u8 *node = PTRAT(who, 0x84); \
        fn_80005078(F32AT(who, 0x19C), F32AT(who, 0x1A0) + F32AT(node, 0x64), F32AT(who, 0x1A4), 317.0f, 92.0f, 2394.0f); \
    }

void fn_8015E910(E910Controller *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;
    GameRecord2C *record = lbl_803381B0->records18;
    u8 *ov = (u8 *)lbl_803381B0 + 0xDF20;
    ModelNode *model;
    int state;

    fn_8018ADAC(e, 0);
    state = e->state;
    switch ((u8)state) {
    case 0:
        actor = fn_8009F3C4(-1, 0x6B707, 4, 0, 0xFF, 3.14159274f, 0.0f, -30000.0f, 0.0f, 0x300201, 0xFF, 0);
        e->actor = actor;
        if (U32AT(lbl_803381B0, 0x128) & 0x200) {
            fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
            fn_801894D8(1);
            e->state = 0x6E;
            return;
        }
        U32AT(lbl_803381B0, 0x128) |= 0x200;
        fn_8018A344(1, 3);
        fn_8009FEC0(4, 3, 6);
        fn_8009FEC0(0x69, 4, 6);
        U32AT(lbl_803381B0, 0xA70) |= 0x2000;
        F32AT(player, 0x194) = 0.0f;
        U32AT(player, 0x7A8) &= ~1;
        fn_800F93A4(player, 6, 0, 0, 6);
        F32AT(player, 0x7EC) = 34.0f;
        fn_8018A6A0((s32)actor, 1, 0.0f, -30000.0f, 0.0f, 0.0f, 1.0f);
        U32AT(actor, 0x8C) = (U32AT(actor, 0x8C) | 0x40000) & ~6;
        S16AT(actor, 0x9D2) = 1;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(1055.0f, 1070.0f, 1990.0f, 0.78f, 5.74f, 1030.0f);
        fn_800D8464(&lbl_802C6280, (s32 *)fn_8011825C(8));
        fn_8012A368(7);
        record->value18 = 0.35f;
        NEXT();
        break;
    case 1:
        if (F32AT(player, 0x64) <= F32AT(player, 0x2D4)) {
            fn_800F93A4(player, 1, 0, 0, 6);
            NEXT();
        }
        break;
    case 2:
        if (e->timer++ > 0x1E) {
            fn_800F93A4(player, 0x74, 0, 1, 0x1E);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(812.0f, 990.0f, 2134.0f, -0.51f, -0.300000072f, 1180.0f);
            NEXT();
        }
        break;
    case 3:
        {
            u8 *game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1B10) += 0.00349065871f;
            F32AT(game, 0x1B00) = F32AT(game, 0x1AF4) = F32AT(game, 0x1AF4) + 3.0f;
        }
        if (e->timer++ > 0xB4) {
            fn_800F93A4(player, 0, 0, 1, 6);
            F32AT(player, 0x184) = 0.0f;
            F32AT(player, 0x188) = 800.0f;
            F32AT(player, 0x18C) = 55.0f;
            F32AT(player, 0x194) = 3.14159274f;
            fn_800050EC(0, 0, 0);
            FOLLOW(player)
            NEXT();
        }
        break;
    case 4:
        fn_800050EC(0, 0, 1);
        FOLLOW(player)
        if (e->timer++ > 0x1E) {
            fn_800F93A4(player, 6, 0, 0, 6);
            F32AT(player, 0x7EC) = 34.0f;
            F32AT(player, 0x194) = 3.14159274f;
            NEXT();
        }
        break;
    case 5:
        F32AT(player, 0x18C) -= 5.0f;
        fn_800050EC(0, 0, 1);
        FOLLOW(player)
        if (F32AT(player, 0x64) <= F32AT(player, 0x2D4)) {
            fn_800F93A4(player, 1, 0, 0, 6);
            fn_80192640((u8 *)player + 0x19C, 1.0f);
            NEXT();
        }
        break;
    case 6:
        if (e->timer++ > 0x1E) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(543.0f, 120.0f, 1840.83997f, 0.19f, 5.44f, 380.0f);
            fn_800F93A4(player, 0, 0, 1, 0x3C);
            F32AT(player, 0x184) = -237.0f;
            F32AT(player, 0x188) = 0.0f;
            F32AT(player, 0x18C) = -300.0f;
            F32AT(player, 0x194) = 0.0f;
            e->timer = 0;
            e->state = 0x14;
        }
        break;
    case 0x14:
        if (e->timer++ > 0x46) {
            e->timer = 0;
            e->state = state + 1;
        }
        break;
    case 0x15:
        if (e->timer++ > 0x1E) {
            fn_8018996C(player, 0xC);
            fn_800F93A4(player, 0x74, 0, 1, 6);
            F32AT(player, 0x194) = 0.0f;
            U32AT(player, 0x17C) = ((((U32AT(player, 0x17C) & ~0x1000000) | 0x800000) & ~0x600000) | 0x100000) & ~0x80000;
            NEXT();
        }
        break;
    case 0x16:
        if (e->timer++ > 0x32) {
            fn_800F93A4(player, 0x77, 0, 1, 0x1E);
            NEXT();
        }
        break;
    case 0x17:
        if (e->timer++ > 2) {
            U32AT(actor, 0x8C) |= 6;
            F32AT(actor, 0x184) = 247.0f;
            F32AT(actor, 0x188) = 900.0f;
            F32AT(actor, 0x18C) = 100.0f;
            NEXT();
        }
        break;
    case 0x18:
        fn_800050EC(0, 0, 1);
        {
            u8 *game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1B04) = F32AT(game, 0x1AF8) = (f32)e->timer * 210.0f / 120.0f + 120.0f;
            F32AT(game, 0x1B0C) = (f32)e->timer * 0.52f / 120.0f + 0.19f;
            F32AT(game, 0x1B24) = (f32)e->timer * 100.0f / 120.0f + 380.0f;
        }
        if (e->timer++ > 0x78) {
            model = (ModelNode *)fn_8019D610(U32AT(actor, 0x84), 4);
            U32AT(ov, 0) |= 1;
            fn_8019D768(model->position, (GameVec3 *)(ov + 4));
            U32AT(lbl_803381B0, 0xA98) |= 0x100;
            NEXT();
        }
        break;
    case 0x19:
        if (e->timer++ > 0x78) {
            {
                u8 *game = (u8 *)lbl_803381B0;
                e->targetX = F32AT(game, 0x19E8);
                e->targetY = F32AT(game, 0x19EC);
                e->targetZ = F32AT(game, 0x19F0);
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8(549.27002f, 102.18f, 1849.31995f, -0.55f, 8.52f, 130.0f);
            record->value18 = 2.44f;
            fn_800F93A4(player, 0x77, 0, 0, 0x1E);
            F32AT(player, 0x184) = 0.0f;
            F32AT(player, 0x188) = 0.0f;
            F32AT(player, 0x18C) = -300.0f;
            F32AT(player, 0x194) = 0.0f;
            U32AT(lbl_803381B0, 0xA98) &= ~0x100;
            NEXT();
        }
        break;
    case 0x1A:
        F32AT(player, 0x194) += 0.3f;
        if (F32AT(player, 0x194) > 2.62f) {
            F32AT(player, 0x194) = 2.62f;
        }
        if (e->timer++ > 0x32) {
            fn_800050EC(0, 0, 0);
            {
                u8 *node = PTRAT(actor, 0x84);
                fn_80005078(F32AT(actor, 0x19C), F32AT(actor, 0x1A0) + F32AT(node, 0x64), F32AT(actor, 0x1A4), e->targetX, e->targetY, e->targetZ);
            }
            record->value18 = -0.73f;
            F32AT(player, 0x184) = 0.0f;
            F32AT(player, 0x188) = 0.0f;
            F32AT(player, 0x18C) = -459.0f;
            F32AT(player, 0x194) = 0.0f;
            NEXT();
        }
        break;
    case 0x1B:
        if (e->timer++ > 0x50) {
            fn_800F93A4(actor, 6, 0, 0, 6);
            U32AT(actor, 0x7A8) &= ~0x20;
            F32AT(actor, 0x7EC) = 34.0f;
            fn_800F93A4(player, 0, 0, 1, 0x64);
            fn_8018996C(player, 0xB);
            NEXT();
        }
        break;
    case 0x1C:
        F32AT(actor, 0x184) -= 3.5f;
        F32AT(actor, 0x18C) -= 3.0f;
        F32AT(actor, 0x2D4) = F32AT(player, 0x2D4);
        F32AT(player, 0x194) = (f32)(100 - e->timer) * 2.62f / 100.0f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(726.969971f, 130.75f, 1933.73999f, 0.21f, -2.17f, 471.0f);
        {
            u8 *game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1BFC) = 1.0f;
            F32AT(game, 0x1C00) = 1.0f;
        }
        e->timer++;
        if (F32AT(actor, 0x64) <= F32AT(actor, 0x2D4)) {
            fn_800F93A4(actor, 1, 0, 0, 6);
            fn_80192640((u8 *)actor + 0x19C, 1.0f);
            fn_80005378(2, 0x1E, 10.0f);
            F32AT(actor, 0x194) = 3.14159274f;
            NEXT();
        }
        break;
    case 0x1D:
        if (e->timer++ > 0x50) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(790.0f, 0.0f, 1991.0f, -0.41f, 3.93f, 120.0f);
            record->value18 = -1.45f;
            F32AT(player, 0x184) = 0.0f;
            F32AT(player, 0x188) = 0.0f;
            F32AT(player, 0x18C) = -320.0f;
            F32AT(player, 0x194) = 0.0f;
            fn_800F93A4(player, 0, 0, 1, 0x3C);
            F32AT(actor, 0x184) = 0.0f;
            F32AT(actor, 0x188) = 0.0f;
            F32AT(actor, 0x18C) = 0.0f;
            F32AT(actor, 0x194) = 2.81f;
            NEXT();
        }
        break;
    case 0x1E:
        if (e->timer++ > 0x50) {
            fn_800F93A4(actor, 0x91, 0, 2, 0x1E);
            NEXT();
        }
        break;
    case 0x1F:
        fn_800050EC(0, 0, 1);
        {
            u8 *game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1B04) = F32AT(game, 0x1AF8) = (f32)e->timer * 100.0f / 120.0f + 0.0f;
            F32AT(game, 0x1B0C) = (f32)e->timer * 0.52f / 120.0f + -0.41f;
            F32AT(game, 0x1B20) = (f32)e->timer * -0.34906587f / 120.0f + 0.0f;
        }
        if (e->timer++ > 0x78) {
            fn_800F93A4(actor, 0x92, 0, 1, 0xA);
            model = (ModelNode *)fn_8019D610(U32AT(actor, 0x84), 4);
            U32AT(ov, 0) |= 1;
            fn_8019D768(model->position, (GameVec3 *)(ov + 4));
            U32AT(lbl_803381B0, 0xA98) |= 0x100;
            fn_8018B3E4(0x483, 0x78, 0, 0);
            NEXT();
        }
        break;
    case 0x20: {
        u8 *game = (u8 *)lbl_803381B0;
        F32AT(game, 0x1B20) = -0.34906587f;
        if (e->timer++ > 0x96) {
            U32AT(game, 0xA98) &= ~0x100;
            e->timer = 0;
            e->state = 0x28;
        }
        break;
    }
    case 0x28:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(714.0f, 80.0f, 1976.0f, 0.29f, 6.21f, 230.0f);
        record->value18 = 0.7f;
        F32AT(player, 0x184) = 0.0f;
        F32AT(player, 0x188) = 0.0f;
        F32AT(player, 0x18C) = 4530.0f;
        F32AT(player, 0x194) = 0.21f;
        U32AT(actor, 0x8C) |= 6;
        F32AT(actor, 0x194) = -2.76f;
        F32AT(actor, 0x184) = 0.0f;
        F32AT(actor, 0x188) = 0.0f;
        F32AT(actor, 0x18C) = 0.0f;
        fn_8012A5D0(1, 6.226f);
        fn_801920D0(2, (s32)lbl_80244148, 1);
        fn_800F93A4(player, 0x8C, 0, 0, 0);
        e->state++;
        break;
    case 0x29:
        if (!(U32AT(player, 0x174) & 0x20000) && fn_8012A650() != 0) {
            e->timer = 0;
            e->state = 0x3C;
        }
        break;
    case 0x3C:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(841.710022f, 110.0f, 1938.57996f, 0.16f, 4.86f, 366.0f);
        record->value18 = -0.35f;
        F32AT(player, 0x184) = 0.0f;
        F32AT(player, 0x188) = 0.0f;
        F32AT(player, 0x18C) = -213.0f;
        F32AT(player, 0x194) = -0.09f;
        U32AT(actor, 0x8C) |= 6;
        F32AT(actor, 0x194) = -2.51f;
        F32AT(actor, 0x184) = 0.0f;
        F32AT(actor, 0x188) = 0.0f;
        F32AT(actor, 0x18C) = 0.0f;
        NEXT();
        break;
    case 0x3D:
        if (e->timer++ > 0x3C) {
            fn_800F93A4(actor, 0x93, 0, 0, 5);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(783.890015f, 70.0f, 2001.51001f, 0.16f, 4.72f, 150.0f);
            NEXT();
        }
        break;
    case 0x3E:
        if (e->timer == 0x46) {
            fn_80005378(2, 0xA, 10.0f);
        }
        if (e->timer++ > 0x8C) {
            e->timer = 0;
            e->state = 0x50;
        }
        break;
    case 0x50:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(726.0f, 100.0f, 1963.0f, 0.22f, 6.94f, 170.0f);
        record->value18 = 0.7f;
        F32AT(player, 0x184) = 0.0f;
        F32AT(player, 0x188) = 0.0f;
        F32AT(player, 0x18C) = -136.0f;
        F32AT(player, 0x194) = 0.21f;
        U32AT(actor, 0x8C) |= 6;
        F32AT(actor, 0x194) = -2.76f;
        F32AT(actor, 0x184) = 0.0f;
        F32AT(actor, 0x188) = 0.0f;
        F32AT(actor, 0x18C) = 0.0f;
        fn_8012A5D0(2, 13.375f);
        fn_801920D0(3, (s32)lbl_80244160, 1);
        fn_800F93A4(player, 0x8D, 0, 0, 0);
        NEXT();
        break;
    case 0x51:
        e->timer++;
        if (!(U32AT(player, 0x174) & 0x20000)) {
            fn_800F93A4(player, 0x8E, 0, 0, 0xA);
            U32AT(player, 0x17C) = ((U32AT(player, 0x17C) & ~0xC00000) | 0x1200000) & ~0x180000;
            e->state++;
        }
        break;
    case 0x52:
        e->timer++;
        if (!(U32AT(player, 0x174) & 0x20000)) {
            fn_800F93A4(player, 0x8F, 0, 0, 0xA);
            U32AT(player, 0x17C) = ((((U32AT(player, 0x17C) & ~0x1000000) | 0x800000) & ~0x600000) | 0x100000) & ~0x80000;
            e->state++;
        }
        break;
    case 0x53:
        e->timer++;
        if (!(U32AT(player, 0x174) & 0x20000)) {
            F32AT(player, 0x184) = 0.0f;
            F32AT(player, 0x188) = 0.0f;
            F32AT(player, 0x18C) = -225.0f;
            F32AT(player, 0x194) = 0.21f;
            fn_800F93A4(player, 0x90, 0, 0, 0xA);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(579.0f, 110.0f, 1921.0f, 0.35f, 7.4f, 140.0f);
            record->value18 = 1.06f;
            e->state++;
        }
        break;
    case 0x54:
        if (!(U32AT(player, 0x174) & 0x20000) && fn_8012A650() != 0) {
            e->state = 0x64;
        }
        break;
    case 0x64:
        fn_8012A1C0(0);
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) == 0) {
            break;
        }
        if (fn_8018AF60(e, 0) != 0) {
            break;
        }
        fn_8018B500(0x8E, 3, 1);
        e->state = 0x6E;
    case 0x6E:
        fn_8012A0E4(0, 2);
        fn_8018AB50(player, 0.0f, -320.0f, 1, 0.0f);
        fn_8018AB50(actor, 0.0f, 0.0f, 1, 3.14159274f);
        U32AT(lbl_803381B0, 0xC5C) |= 0x80000000;
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

s32 fn_80188E78(void *e, int a);
s32 fn_8019C7CC(void *o);

void fn_8015FDF4(u8 *e) {
    GameEntity *player = &lbl_802C6280;
    int state;
    fn_8018ADAC(e, 0);
    state = e[0x90];
    switch ((u8)state) {
    case 0:
        e[0x90] = state + 1;
    case 1:
        if (fn_80188E78(e, 3) != 0) {
            e[0x90] = 0x64;
        }
        break;
    case 0x64:
        e[0x90] = state + 1;
        break;
    case 0x65:
        if (fn_8018AF60(e, 4) != 0) {
            break;
        }
        e[0x90] = 0x6E;
    case 0x6E:
        fn_8019C7CC(*(void **)(e + 0xD8));
        fn_8019C7CC(*(void **)(e + 0xDC));
        fn_801894D8(1);
        fn_8018AB50(player, 0.0f, -320.0f, 1, 0.0f);
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        __asm__ volatile("" ::: "memory");
        break;
    }
}


#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define PTRAT(p, o) (*(void **)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub91, sub92;
    u8 pad93[0x9C - 0x93];
    s16 timer, index;
    u8 padA0[4];
    f32 phase;
    u8 padA8[0xD0 - 0xA8];
    s32 handleD0;
    u8 padD4[4];
    GameEntity *a;
    GameEntity *b;
    GameEntity *c;
    GameEntity *d;
    GameEntity *g;
    GameEntity *f;
    u8 padF0[0x198 - 0xF0];
    s32 fade;
} FF04Controller;

s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
void fn_8018A744(void *e, int a);
s32 fn_8019CF9C(void *e);
s32 fn_8019C7CC(void *o);
void *fn_8009F844(s32);
s32 fn_8009F7C4(s32);
void fn_8018A344(s32, s32);
void fn_800D75D4(s32);
s32 fn_80190B90(void *, s32, s32);
void fn_800FE8D8(void *, s32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_8009FEC0(s16, s16, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
int fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_8018A6A0(s32, s32, f32, f32, f32, f32, f32);
s32 fn_800A42C4(GameEntity *, s32, s32, s32, s32);
GameEntity *fn_8019D610(u32, s32);
void fn_8018996C(void *object, u32 index);
void *fn_800F49B4(s32);
void *fn_8011C894(s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8012A5D0(s32 index, f32);
void fn_801920D0(s32, s32, s32);
s32 fn_8012A650(void);
s32 fn_8012A200(int a);
void fn_8012A1C0(s32 index);
void fn_8012A620(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
s32 fn_80005378(s32, s32, f32);
void fn_80005490(s32);
f64 fn_801B5398(f32);
f32 fn_800E90A4(void *, void *);
f32 sqrtf(f32);
void fn_8018A220(s32, s32, s32, f32, f32, f32);

extern const u8 lbl_80244184[];

#define NEXT() \
    e->timer = 0; \
    e->state++

void fn_8015FF04(FF04Controller *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *a = e->a;
    GameEntity *b = e->b;
    GameEntity *c = e->c;
    GameEntity *d = e->d;
    GameEntity *g = e->g;
    GameEntity *boss = fn_8009F844(4);
    GameEntity *f = e->f;
    GameRecord2C *record = lbl_803381B0->records18;
    u8 state;

    fn_8018ADAC(e, 0);
    state = e->state;
    switch ((u8)state) {
    case 0:
        if (fn_8009F7C4(4) != 0) {
            fn_8018A344(3, 3);
            fn_800D75D4(0xB);
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 1:
        if (fn_80190B90(e, 4, 8) != 0) {
            if (boss != NULL) {
                fn_800FE8D8(boss, 6, 0, 0, 0);
            }
            U32AT(lbl_803381B0, 0xA98) &= ~0x100000;
            U32AT(boss, 0x8C) |= 4;
            fn_800E28FC(0x14000000, -1, 0, 0xA0, 0);
            e->state = 0x14;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 0x14: {
        void *x;
        void *y;
        a = fn_8009F3C4(-1, 0x6B707, 0xA9, 0, 0xFF, -0.82f, 0.0f, 0.0f, 0.0f, 0x100201, 0xFF, 0);
        e->a = a;
        b = fn_8009F3C4(-1, 0x20007, 0x79, 0, 0xFF, 3.14159274f, 800.0f, 0.0f, -3000.0f, 0x202, 0xFF, 0);
        e->b = b;
        c = fn_8009F3C4(-1, 0x20007, 0x78, 0, 0xFF, 1.57079637f, -1000.0f, 50.0f, -3050.0f, 0x202, 0xFF, 0);
        e->c = c;
        d = fn_8009F3C4(-1, 0x20007, 0x78, 0, 0xFF, 1.57079637f, -1000.0f, -30.0f, -2980.0f, 0x202, 0xFF, 0);
        e->d = d;
        g = fn_8009F3C4(-1, 0x20007, 0x78, 0, 0xFF, 1.57079637f, -1000.0f, 0.0f, -3000.0f, 0x202, 0xFF, 0);
        e->g = g;
        f = (GameEntity *)fn_800F47C8(0.0f, -1, 7, 0x6B, 0, 0xFF, 1110.0f, 0.0f, -4630.0f, 0x202, 0);
        e->f = f;
        fn_8018A744(e, 4);
        fn_8018A344(1, 3);
        fn_8009FEC0(4, 3, 6);
        fn_8009FEC0(0xA9, 3, 6);
        fn_8009FEC0(0x49, 4, 6);
        fn_8009FEC0(0x4A, 4, 6);
        fn_8009FEC0(0x79, 3, 6);
        fn_8009FEC0(0x78, 3, 6);
        fn_8009FEC0(0x69, 4, 6);
        fn_8009FEC0(0x6B, 4, 6);
        U32AT(lbl_803381B0, 0xA70) |= 0x2000;
        U32AT(player, 0x7A8) |= 0x20;
        fn_8018A6A0((s32)a, 1, 0.0f, 0.0f, 0.0f, -0.82f, 1.0f);
        U32AT(a, 0x8C) &= ~0xB000;
        PTRAT(a, 0x2CC) = (u8 *)fn_8019D610(U32AT(a, 0x84), 4) + 0xA0;
        fn_800A42C4(a, 0x80000000, 0, 1, 6);
        fn_8018996C(a, 0x10);
        U32AT(a, 0x8C) &= ~4;
        fn_8018A6A0((s32)boss, 1, 0.0f, 0.0f, 0.0f, -0.82f, 1.0f);
        U32AT(boss, 0x8C) &= ~0xB000;
        {
            u8 *node = (u8 *)fn_8019D610(U32AT(boss, 0x84), 4);
            u8 *game = (u8 *)lbl_803381B0;
            PTRAT(boss, 0x2CC) = node + 0xA0;
            U32AT(b, 0x8C) &= ~4;
            U32AT(c, 0x8C) &= ~4;
            U32AT(d, 0x8C) &= ~4;
            U32AT(g, 0x8C) &= ~4;
            U32AT(f, 0x8C) &= ~4;
            {
                u32 flags = U32AT(game, 0xA80);
                flags |= 0xC0000;
                flags |= 0x8000;
                flags &= ~0x30000u;
                U32AT(game, 0xA80) = flags;
            }
            U32AT(game, 0xA90) &= ~0x40000000;
        }
        F32AT(fn_800F49B4(0x69), 0xA4) = 0.0f;
        x = fn_8011C894(1);
        y = fn_8011C894(0x1AF);
        if (x != NULL) {
            U32AT(x, 0x8C) &= ~4;
            U32AT(x, 0x7A8) &= ~0x40;
        }
        if (y != NULL) {
            U32AT(y, 0x8C) &= ~4;
            U32AT(y, 0x7A8) &= ~0x40;
        }
        U32AT(lbl_803381B0, 0xA90) |= 0x20000000;
        fn_8012A1C0(0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(20.0f, 100.0f, 0.0f, -0.46f, -0.98f, 111.0f);
        e->timer = 0;
        e->phase = 0.0f;
        e->state++;
        break;
    }
    case 0x15:
        if (e->timer == 10) {
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
        }
        if (e->timer == 0x14) {
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
        }
        if (e->timer == 0x28) {
            fn_800E28FC(0x14000000, -1, 0, 0x1E, 0);
        }
        if (e->timer == 0x50) {
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
        }
        if (e->timer == 0x5A) {
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
        }
        if (e->timer == 0x64) {
            fn_800E28FC(0x14000000, -1, 0, 0x14, 0);
        }
        if (e->timer++ > 0x78) {
            fn_800E28FC(0x14000000, -1, 0, 0xD2, 0);
            {
                u8 *game = (u8 *)lbl_803381B0;
                U32AT(boss, 0x8C) &= ~4;
                U32AT(a, 0x8C) |= 4;
                U32AT(game, 0xA98) |= 0x100000;
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 110.0f, 0.0f, 0.31f, -1.57f, 90.0f);
            e->timer = 0;
            e->phase = 0.0f;
            e->state++;
        }
        break;
    case 0x16:
        if (e->timer++ > 0xA0) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x78, 0);
            e->timer = 0;
            e->phase = 0.0f;
            e->state++;
        }
        break;
    case 0x17: {
        f64 baseZ;
        F32AT(a, 0x60) += 10.0f;
        F32AT(a, 0x64) += 5.0f;
        baseZ = a->transform.position.z;
        a->transform.position.z = fn_801B5398(e->phase * 3.14159274f / 180.0f) * 5.0 + baseZ;
        e->phase += 4.0f;
        if (e->phase >= 360.0f) {
            e->phase -= 360.0f;
        }
        if (fn_800E2A20(e->fade) != 0) {
            fn_800E2A5C(e->fade);
            U32AT(a, 0x7A8) |= 0x80000000;
            e->fade = fn_800E28FC(0x14000000, 0xFF, 0, 0x78, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(812.0f, 990.0f, 2134.0f, -0.51f, -0.300000072f, 1180.0f);
            {
                u32 flags = U32AT(lbl_803381B0, 0xA80);
                flags &= ~0xC0000u;
                flags &= ~0x18000u;
                U32AT(lbl_803381B0, 0xA80) = flags;
            }
            F32AT(player, 0x184) = 0.0f;
            F32AT(player, 0x188) = 0.0f;
            F32AT(player, 0x18C) = -200.0f;
            F32AT(player, 0x194) = 0.0f;
            F32AT(player, 0x2D4) = 0.0f;
            fn_800F93A4(player, 0x74, 0, 1, 6);
            e->timer = 0;
            e->state = 0x28;
        }
        break;
    }
    case 0x28:
        {
            u8 *game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1B10) += 0.00349065871f;
            F32AT(game, 0x1B00) = F32AT(game, 0x1AF4) = F32AT(game, 0x1AF4) + 3.0f;
        }
        if (e->timer++ > 0xC8) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(543.0f, 120.0f, 1840.83997f, 0.19f, 5.41f, 380.0f);
            U32AT(b, 0x8C) |= 4;
            U32AT(c, 0x8C) |= 4;
            U32AT(d, 0x8C) |= 4;
            U32AT(g, 0x8C) |= 4;
            U32AT(f, 0x8C) |= 4;
            fn_800F93A4(player, 0x74, 0, 1, 0x1E);
            U32AT(player, 0x7A8) &= ~0x20;
            F32AT(player, 0x184) = -237.0f;
            F32AT(player, 0x188) = 0.0f;
            F32AT(player, 0x18C) = -300.0f;
            F32AT(player, 0x194) = 0.0f;
            NEXT();
        }
        break;
    case 0x29:
        if (e->timer == 10) {
            fn_80005378(2, 10, 5.0f);
        }
        if (e->timer == 0x28) {
            fn_80005378(2, 10, 5.0f);
        }
        if (e->timer++ > 0x3C) {
            fn_800F93A4(player, 0x77, 0, 1, 0x1E);
            NEXT();
        }
        break;
    case 0x2A:
        if (e->timer == 0x1E) {
            fn_80005378(2, 10, 5.0f);
        }
        if (e->timer++ > 0x46) {
            e->timer = 0;
            e->state = 0x3C;
        }
        break;
    case 0x3C:
        U32AT(lbl_803381B0, 0xA80) |= 0xC0000;
        fn_800FE8C0(b, 1, 1);
        fn_800FE8C0(c, 1, 0);
        fn_800FE8C0(d, 1, 0);
        fn_800FE8C0(g, 1, 0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(-37.6300011f, -20.0f, -3281.0f, -0.05f, -7.19f, 1030.0f);
        NEXT();
        break;
    case 0x3D:
        if (F32AT(b, 0x60) < 2000.0f) {
            fn_800FE8C0(c, 1, 1);
            NEXT();
        }
        break;
    case 0x3E:
        if (sqrtf(fn_800E90A4((u8 *)b + 0x60, (u8 *)c + 0x60)) < 500.0f) {
            fn_800FE8C0(b, 1, 2);
            fn_800FE8C0(c, 1, 2);
            fn_800FE8C0(d, 1, 1);
            NEXT();
        }
        break;
    case 0x3F:
        if (sqrtf(fn_800E90A4((u8 *)b + 0x60, (u8 *)d + 0x60)) < 500.0f) {
            fn_800FE8C0(b, 1, 2);
            fn_800FE8C0(d, 1, 2);
            fn_800FE8C0(g, 1, 1);
            NEXT();
        }
        break;
    case 0x40:
        if (sqrtf(fn_800E90A4((u8 *)b + 0x60, (u8 *)g + 0x60)) < 500.0f) {
            e->handleD0 = fn_80005378(2, -1, 60.0f);
            fn_800FE8C0(b, 1, 3);
            fn_800FE8C0(g, 1, 2);
            NEXT();
        }
        break;
    case 0x41:
        if (e->timer++ > 0x3C) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x78, 0);
            e->timer = 0;
            e->state = 0x50;
        }
        break;
    case 0x50:
        if (fn_800E2A20(e->fade) != 0) {
            fn_800E2A5C(e->fade);
            e->fade = fn_800E28FC(0x14000000, 0xFF, 0, 0x78, 0);
            U32AT(b, 0x7A8) |= 0x80000000;
            fn_80005490((s16)e->handleD0);
            e->handleD0 = fn_80005378(2, -1, 5.0f);
            U32AT(lbl_803381B0, 0xA80) &= ~0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(347.0f, 200.0f, 3056.0f, 0.11f, -1.57f, 560.0f);
            U32AT(player, 0x8C) &= ~0x40000;
            F32AT(player, 0x60) = 348.0f;
            F32AT(player, 0x64) = 200.0f;
            F32AT(player, 0x68) = 2125.0f;
            F32AT(player, 0x6C) = -1.57079637f;
            F32AT(player, 0x70) = 0.0f;
            F32AT(player, 0x74) = 0.0f;
            U32AT(player, 0x7A8) |= 0x20;
            record->value4 = -170.0f;
            record->valueC = -292.0f;
            U32AT(lbl_803381B0, 0xA90) |= 0x8000000;
            e->phase = 0.0f;
            NEXT();
        }
        break;
    case 0x51:
        F32AT(lbl_803381B0, 0x1B20) = e->phase * 3.14159274f / 180.0f;
        e->phase -= 1.0f;
        if (e->phase < -90.0f) {
            fn_800F93A4(player, 0x46, 0, 1, 6);
            NEXT();
        }
        break;
    case 0x52:
        F32AT(player, 0x68) -= -22.0f;
        if (F32AT(player, 0x68) >= 3162.0f) {
            F32AT(player, 0x68) = 3162.0f;
            fn_800F93A4(player, 0x38, 0, 0, 6);
            NEXT();
        }
        break;
    case 0x53:
        if (e->timer++ > 0x78 && fn_8012A650() != 0) {
            fn_8012A5D0(3, 7.656f);
            fn_801920D0(1, (s32)lbl_80244184, 1);
            fn_800F93A4(player, 0x39, 0, 0, 6);
            NEXT();
        }
        break;
    case 0x54:
        if (U32AT(player, 0x174) & 0x10000) {
            fn_800F93A4(player, 0x74, 0, 1, 6);
            NEXT();
        }
        break;
    case 0x55:
        if (e->timer == 0x32) {
            fn_800F93A4(player, 0x77, 0, 1, 0x1E);
        }
        if (e->timer++ > 0x12C) {
            fn_800F93A4(player, 6, 0, 0, 6);
            F32AT(player, 0x7EC) = 34.0f;
            NEXT();
        }
        break;
    case 0x56:
        F32AT(player, 0x64) += 15.0f;
        F32AT(player, 0x68) -= F32AT(player, 0x7EC);
        F32AT(player, 0x7EC) -= 1.8f;
        if (e->timer++ > 0x3C) {
            e->timer = 0;
            e->state = 0x64;
            fn_8012A620();
        }
        break;
    case 0x64:
        fn_8012A1C0(0);
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) == 0) {
            break;
        }
        if (fn_8018AF60(e, 0) != 0) {
            break;
        }
        e->state = 0x6E;
    case 0x6E:
        fn_80005490((s16)e->handleD0);
        fn_8019C7CC(e->f);
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        fn_8018A220(3, 4, 0, 0.0f, 0.0f, 0.0f);
        break;
    }
}
