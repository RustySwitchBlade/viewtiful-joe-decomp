#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32AT(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S8AT(p, o) (*(s8 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub;
    u8 phase;
    u8 pad93[0x9C - 0x93];
    s16 timer;
    u8 pad9E[0xA0 - 0x9E];
    s16 waitA0;
    s16 padA2;
    f32 valueA4;
    f32 rateA8;
    f32 limitAC;
    f32 progressB0;
    u8 padB4[0xD0 - 0xB4];
    s32 handleD0;
    s32 valueD4;
    GameEntity *obj;
    GameEntity *objDC;
    GameEntity *objE0;
    GameEntity *objE4;
    GameEntity *objE8;
    GameEntity *objEC;
    s32 objF0;
    u8 padF4[0x198 - 0xF4];
    union {
        s32 fade;
        u32 gates[1];
    } u198;
    u8 pad19C[0x1A0 - 0x19C];
    s16 steps[16];
    s32 value1C0;
} Ctl54F0;

void fn_8018B180(s32, s32);
void fn_8009F65C(s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_8018A744(void *e, int a);
void *fn_8009F844(s32);
typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} ModelNode;
ModelNode *fn_8019D610(u32, s32);
void fn_8019D768(GameVec3, GameVec3 *);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_8018A220(s32, s32, s32, f32, f32, f32);
void fn_8019CF9C(void *);
extern void *lbl_80338248;
void fn_80166D78(Ctl54F0 *, s32);
void fn_80167320(Ctl54F0 *, s32);
void fn_801678A4(Ctl54F0 *, s32);
void fn_80167FB0(Ctl54F0 *, s32);
void fn_80168710(Ctl54F0 *, s32);
void fn_80168C50(Ctl54F0 *, s32);
void fn_80168D40(Ctl54F0 *, s32);
s32 fn_80129D10(s32, s32);
void fn_8019C7CC(void *);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
u8 *fn_800C513C(s32, s32, GameVec3 *);
u32 fn_8019D630(void);
void fn_80005078(f32, f32, f32, f32, f32, f32);
#define U8AT(p, o) (*(u8 *)((u8 *)(p) + (o)))
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
s32 fn_80005378(s32, s32, f32);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_80166A88(Ctl54F0 *);

typedef struct {
    s32 id;
    s32 flags;
    s32 kind;
    s32 variant;
    s32 value10;
    s32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s32 flags24;
    u8 group;
} SpawnDesc;

typedef struct {
    s32 count;
    SpawnDesc *table;
} SpawnGroup;

typedef struct {
    u8 value0, index, value2, value3;
    s16 value4, value6, value8;
    u8 valueA, valueB;
} WaveParams;

void fn_8018D1FC(Ctl54F0 *, s32, WaveParams *, SpawnGroup *, s32);

/* The done bits start at +0x198; the original indexes them from the start of
 * the object, which keeps the +0x198 as a displacement. */
#define GATES(e) ((u32 *)(e))
#define PTRAT(p, o) (*(void **)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
s32 fn_8009F7C4(s32);
#define VECAT(p, o) (*(GameVec3 *)((u8 *)(p) + (o)))

static inline f32 bezier(f32 t, f32 p0, f32 p1, f32 p2) {
    return (1.0f - t) * (1.0f - t) * p0 + 2.0f * t * (1.0f - t) * p1 + t * t * p2;
}

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_80003480(void);
void PSVECAdd(const GameVec3 *, const GameVec3 *, GameVec3 *);

void fn_80165364(Ctl54F0 *e) {
    s32 obj;
    u32 skip;

    skip = *(volatile s32 *)((u8 *)lbl_803381B0 + 0x144) & 0x2000000;
    if (skip != 0) {
        e->objEC = fn_8009F3C4(-1, 0x10940007, 0x36, 0, 0xFF, -1.5707964f, 0.0f, 950.0f, 13521.0f, 0x1000202, 0xFF, 0);
        fn_80166A88(e);
        fn_800FE8C0((GameEntity *)e, 5, 0);
        return;
    }
    e->objE8 = fn_8009F3C4(-1, 0x50940007, 0x35, 0, 0xFF, -1.55f, 400.0f, 950.0f, 13513.0f, 0x1000202, 0xFF, 0);
    e->objEC = fn_8009F3C4(-1, 0x50940003, 0x36, 0, 0xFF, -1.5707964f, 0.0f, 950.0f, 13521.0f, 0x1000202, 0xFF, 0);
    obj = fn_800F47C8(-1, 0x40040047, 0xBD, 0, 0xFF, -1.55f, 0.0f, 950.0f, 13513.0f, 0x1000202, 0);
    e->sub = skip;
    e->objF0 = obj;
    e->state++;
}

void fn_801654F0(Ctl54F0 *e) {
    switch (e->sub) {
    case 0:
        if (S32AT(lbl_803381B0, 0xAB0) < 0) {
            fn_8018B180(0xF05, 1);
            fn_8009F65C(1);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 1:
        fn_8018A344(3, 3);
        fn_8009FEC0(0x17, 3, 6);
        fn_8009FEC0(0x67, 3, 6);
        fn_8009FEC0(0x68, 3, 6);
        fn_8009FEC0(0x69, 3, 6);
        fn_8009FEC0(0x57, 3, 6);
        fn_8009FEC0(0x35, 3, 6);
        fn_8009FEC0(0x36, 3, 6);
        fn_8009FEC0(0xBD, 4, 6);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(7962.0f, 1060.0f, 7750.0f, -0.1f, 4.99f, 1160.0f);
        e->obj = fn_8009F3C4(-1, 0x6B707, 0x17, 0, 0xFF, 3.14159274f, 0.0f, 1000.0f, 14045.0f, 0x300201, 0xFF, 0);
        fn_800FE8D8(e->obj, 6, 1, 0, 0);
        e->timer = 0;
        e->sub++;
        break;
    case 2:
        if (e->timer++ > 60) {
            u8 *game;
            fn_800FE8D8(e->obj, 6, 0, 0, 0);
            game = (u8 *)lbl_803381B0;
            U32AT(game, 0xC5C) |= 0x2000000;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 3:
        if (e->timer++ > 30) {
            fn_800FE8C0(e->obj, 1, 0);
            fn_8018A744(e, 0);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 4:
        if (fn_8009F844(0x17) == NULL) {
            e->timer = 0;
            e->state++;
            e->sub = 0;
            if (S8AT(lbl_803381B0, 0xF1) <= 1) {
                e->state++;
            }
        }
        break;
    }
}

void fn_8016579C(Ctl54F0 *e) {
    switch (e->sub) {
    case 0:
        if (e->timer++ > 60) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x17, 3, 6);
            fn_8009FEC0(0x67, 3, 6);
            fn_8009FEC0(0x68, 3, 6);
            fn_8009FEC0(0x69, 3, 6);
            fn_8009FEC0(0x57, 3, 6);
            fn_8009FEC0(0x35, 3, 6);
            fn_8009FEC0(0x36, 3, 6);
            fn_8009FEC0(0xBD, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(6790.0f, 1100.0f, 7757.0f, -0.51f, 5.45f, 770.0f);
            e->obj = fn_8009F3C4(-1, 0x6B707, 0x17, 0, 0xFF, 0.0f, 0.0f, 1000.0f, 12700.0f, 0x300201, 0xFF, 0);
            fn_800FE8D8(e->obj, 6, 1, 0, 0);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 1:
        if (e->timer++ > 60) {
            fn_800FE8D8(e->obj, 6, 0, 0, 0);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 2:
        if (e->timer++ > 0) {
            fn_800FE8C0(e->obj, 1, 0);
            fn_8018A744(e, 0);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 3:
        if (fn_8009F844(0x17) == NULL) {
            e->timer = 0;
            e->state++;
            e->sub = 0;
        }
        break;
    }
}

void fn_80165A04(Ctl54F0 *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj;

    switch (e->sub) {
    case 0:
        if (e->timer++ > 60) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x97, 3, 6);
            fn_8009FEC0(0x35, 3, 6);
            fn_8009FEC0(0x36, 3, 6);
            fn_8009FEC0(0xBD, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(7201.0f, 1210.0f, 7456.0f, 0.32f, 6.32f, 310.0f);
            obj = fn_8009F3C4(-1, 0x6B707, 0x97, 0, 0xFF, 4.71238899f, 1000.0f, 730.0f, 13525.0f, 0x300201, 0xFF, 0);
            e->obj = obj;
            fn_800FE8D8(obj, 6, 1, 0, 0);
            fn_8012A478();
            e->timer = 0;
            e->sub++;
        }
        break;
    case 1:
        if (fn_8012A4B0() != 0) {
            fn_8012A368(6);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 2:
        obj = e->obj;
        obj->position184.y += 10.0f;
        if (obj->position184.y >= 1180.0f) {
            e->timer = 0;
            e->sub++;
        }
        break;
    case 3:
        if (++e->timer > 59) {
            fn_80005378(2, 30, 10.0f);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 4:
        obj = e->obj;
        obj->position184.x -= 30.0f;
        obj->position184.y += 15.0f;
        if (obj->position184.x <= 200.0f) {
            e->timer = 0;
            e->sub++;
        }
        break;
    case 5:
        if (fn_8012A4B0() != 0) {
            obj = e->obj;
            fn_800FE8C0(obj, 1, 0);
            obj->position184.x = 0.0f;
            obj->position184.y = 2000.0f;
            obj->position184.z = 12600.0f;
            obj->referenceY = player->position184.y;
            F32AT(obj, 0x194) = 0.0f;
            fn_8018A744(e, 0);
            e->timer = 0;
            e->state++;
            e->sub = 0;
        }
        break;
    }
}

typedef struct {
    u32 flags;
    f32 x, y;
} Overlay;

void fn_80165CE4(Ctl54F0 *e) {
    GameEntity *player = &lbl_802C6280;
    Overlay *ov = (Overlay *)((u8 *)lbl_803381B0 + 0xDF20);
    GameEntity *obj;
    u8 *fx;
    s16 i;

    switch (e->sub) {
    case 0:
        obj = e->obj;
        if (obj->kind90 == 3 || fn_8009F844(0x97) == NULL) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0x97, 3, 6);
            fn_8009FEC0(0x35, 3, 6);
            fn_8009FEC0(0x36, 3, 6);
            fn_8009FEC0(0xBD, 4, 6);
            fn_8009FEC0(0x4D, 3, 6);
            fn_8009FEC0(0x4E, 3, 6);
            fn_8009FEC0(0x4F, 3, 6);
            fn_8009F65C(1);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(7201.0f, 1280.0f, 7903.0f, 0.29f, 6.6f, 880.0f);
            fn_8012A478();
            obj->position184.x = 0.0f;
            obj->position184.y = 1700.0f;
            obj->position184.z = 13522.0f;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 1:
        if (fn_8012A4B0() != 0) {
            fn_8012A368(7);
            e->sub++;
        }
        break;
    case 2:
        if (fn_8009F844(0x97) == NULL) {
            fn_80005378(2, 60, 10.0f);
            obj = e->objE8;
            obj->flags7A8 |= 0x80000000;
            fn_8019C7CC(e->objF0);
            obj = e->objEC;
            obj->flags8C |= 4;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(7194.0f, 1015.0f, 7903.0f, 0.6f, 0.03f, 1610.0f);
            lbl_803381B0->flagsA80 &= ~0xC0000;
            fn_800F93A4(player, 6, 0, 0, 6);
            player->flags7A8 &= ~0x20;
            player->value7EC = 34.0f;
            player->position184.x = 0.0f;
            player->position184.y = 1000.0f;
            player->position184.z = 13515.0f;
            F32AT(player, 0x194) = 0.0f;
            for (i = 0; i < 5; i++) {
                GameVec3 pos = obj->vector19C;

                fx = fn_800C513C(0x128, 0, &pos);
                if (fx != NULL) {
                    F32AT(fx, 0x98) = 10.0f;
                    F32AT(fx, 0x9C) = 0.3f;
                    F32AT(fx, 0xA0) = 1.0f;
                    U8AT(fx, 0x10B) = fn_8019D630() % 5 + 5;
                    F32AT(fx, 0xB4) = 240.0f;
                    U32AT(fx, 0x10C) = 0x1040500;
                    F32AT(fx, 0xC4) = 0.98f;
                    if (fn_8019D630() & 1) {
                        U32AT(fx, 0xD0) |= 4;
                    }
                    U32AT(fx, 0xD0) |= 0x8000;
                }
            }
            e->timer = 0;
            e->sub++;
        }
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80005078(player->vector19C.x, player->vector19C.y + F32AT(player->value84, 0x64), player->vector19C.z,
                    lbl_803381B0->position19E8.x, lbl_803381B0->position19E8.y, lbl_803381B0->position19E8.z);
        if (player->transform.position.y <= player->referenceY) {
            fn_800F93A4(player, 1, 0, 0, 6);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 4:
        if (e->timer++ > 30) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(7223.0f, 110.0f, 7902.0f, -0.06f, 6.25f, 180.0f);
            fn_800F93A4(player, 0, 0, 1, 60);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 5:
        if (e->timer++ > 60) {
            fn_800F93A4(player, 0x74, 0, 1, 6);
            F32AT(player, 0x194) = 0.0f;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 6:
        fn_80166A88(e);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(7230.0f, 350.0f, 7712.0f, 0.08f, 6.25f, 180.0f);
        e->timer = 0;
        e->sub++;
        break;
    case 7:
        obj = e->obj;
        obj->position184.z += 30.0f;
        obj = e->objDC;
        obj->position184.z += 30.0f;
        obj = e->objE0;
        obj->position184.z += 30.0f;
        obj = e->objE4;
        obj->position184.z += 30.0f;
        obj = e->obj;
        if (obj->position184.z >= 23100.0f) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(7219.0f, 200.0f, 7693.0f, 0.15f, 6.28f, 400.0f);
            F32AT(lbl_803381B0, 0x1C00) = F32AT(lbl_803381B0, 0x1BFC) = 0.1f;
            fn_800F93A4(player, 0x76, 0, 0, 3);
            F32AT(player, 0x194) = 1.57079637f;
            lbl_803381B0->flagsA80 |= 0x3000000;
            ov->flags |= 1;
            ov->x = lbl_803381B0->viewportWidth >> 1;
            ov->y = lbl_803381B0->viewportHeight >> 1;
            lbl_803381B0->flagsA98 |= 0x100;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 8:
        if (e->timer++ > 100) {
            fn_8018A744(e, 4);
            fn_800FE8C0((GameEntity *)e, 5, 0);
        }
        break;
    }
}

void fn_8016640C(Ctl54F0 *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity *obj;

    switch (e->sub) {
    case 0:
        if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
            f32 move = step * 30.0f;

            obj = e->obj;
            obj->position184.z += move;
            obj = e->objDC;
            obj->position184.z += move;
            obj = e->objE0;
            obj->position184.z += move;
            obj = e->objE4;
            obj->position184.z += move;
            if (obj->position184.z >= 26500.0f) {
                obj->position184.z = 26500.0f;
                e->timer = 0;
                e->sub++;
            }
        }
        break;
    case 1:
        if (++e->timer > 0) {
            obj = e->obj;
            obj->position184.z = 20800.0f;
            obj = e->objDC;
            obj->position184.z = 19400.0f;
            obj = e->objE0;
            obj->position184.z = 18000.0f;
            obj = e->objE4;
            obj->position184.z = 16600.0f;
            e->sub = 0;
        }
        break;
    }
    lbl_803381B0->flagsA78 |= 0x400000;
    fn_800050EC(0, 0, 1);
    fn_80004FF8(7029.0f, 220.0f, 7895.0f, 0.18f, 6.14f, 690.0f);
    {
        Game *game = lbl_803381B0;

        F32AT(game, 0x1AF8) += player->transform.position.y;
        if (game->flagsA90 & 0x400000) {
            e->sub = 0;
            e->state++;
        }
    }
    if (player->position184.y > 720.0f) {
        player->position184.y = 720.0f;
    }
}

void fn_801665E4(Ctl54F0 *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity *obj;
    ModelNode *model;

    switch (e->sub) {
    case 0:
        fn_8018A344(1, 3);
        fn_8009FEC0(0x35, 3, 6);
        fn_8009FEC0(0x36, 3, 6);
        fn_8009FEC0(0xBD, 4, 6);
        fn_8009FEC0(0x4D, 3, 6);
        fn_8009FEC0(0x4E, 3, 6);
        fn_8009FEC0(0x4F, 3, 6);
        obj = e->obj;
        obj->position184.z = 24700.0f;
        obj->flags8C &= ~0x8000;
        obj = e->objDC;
        obj->position184.z = 23300.0f;
        obj->flags8C &= ~0x8000;
        obj = e->objE0;
        obj->position184.z = 21900.0f;
        obj->flags8C &= ~0x8000;
        obj = e->objE4;
        obj->position184.z = 20500.0f;
        obj->flags8C &= ~0x8000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(7224.0f, 565.0f, 7934.0f, -0.13f, 5.86f, 611.0f);
        fn_800F93A4(player, 1, 0, 0, 0);
        player->position184.x = 0.0f;
        player->position184.y = 585.0f;
        player->position184.z = 24639.0f;
        player->referenceY = 585.0f;
        F32AT(player, 0x194) = 0.0f;
        player->flags7A8 |= 0x20;
        player->flags8C &= ~0x8000;
        fn_8012A478();
        e->timer = 0;
        e->sub++;
        break;
    case 1:
        if (fn_8012A4B0() != 0) {
            fn_8012A368(8);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 2:
        model = fn_8019D610(player->value84, 4);
        {
            u8 *overlay = (u8 *)lbl_80338248;

            U32AT(overlay, 0) |= 1;
            fn_8019D768(model->position, (GameVec3 *)(overlay + 4));
        }
        {
            Game *game = lbl_803381B0;

            game->flagsA98 |= 0x100;
            if (++e->timer > 90) {
                game->flagsA98 &= ~0x100;
                e->timer = 0;
                e->sub++;
            }
        }
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(7224.0f, 685.0f, 7934.0f, -0.13f, 3.35f, 161.0f);
        {
            f32 move = step * 30.0f;

            obj = e->obj;
            obj->position184.z += move;
            obj = e->objDC;
            obj->position184.z += move;
            obj = e->objE0;
            obj->position184.z += move;
            obj = e->objE4;
            obj->position184.z += move;
            player->position184.z += move;
        }
        obj = e->obj;
        if (obj->position184.z >= 25700.0f) {
            e->u198.fade = fn_800E28FC(0x4000000, 0, 0xFF, 0xA0, 0);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 4:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(7224.0f, 815.0f, 7934.0f, -0.38f, 3.21f, 1201.0f);
        {
            u8 *game = (u8 *)lbl_803381B0;

            F32AT(game, 0x1C00) = F32AT(game, 0x1BFC) = 0.9f;
        }
        {
            f32 move = step * 30.0f;

            obj = e->obj;
            obj->position184.z += move;
            obj = e->objDC;
            obj->position184.z += move;
            obj = e->objE0;
            obj->position184.z += move;
            obj = e->objE4;
            obj->position184.z += move;
            player->position184.z += move;
        }
        if (fn_800E2A20(e->u198.fade) != 0) {
            fn_8018A744(e, 0);
            fn_8018A220(4, 1, 0, 0.0f, 0.0f, 0.0f);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_80166A88(Ctl54F0 *e) {
    e->obj = fn_8009F3C4(-1, 0x10140007, 0x4F, 0, 0xFF, 3.1415927f, 0.0f, 233.0f, 20800.0f, 0x202, 0xFF, 0);
    e->objDC = fn_8009F3C4(-1, 0x10140007, 0x4E, 1, 0xFF, 3.1415927f, 0.0f, 233.0f, 19400.0f, 0x202, 0xFF, 0);
    e->objE0 = fn_8009F3C4(-1, 0x10140007, 0x4E, 2, 0xFF, 3.1415927f, 0.0f, 233.0f, 18000.0f, 0x202, 0xFF, 0);
    e->objE4 = fn_8009F3C4(-1, 0x10140007, 0x4D, 3, 0xFF, 3.1415927f, 0.0f, 233.0f, 16600.0f, 0x202, 0xFF, 0);
    e->handleD0 = fn_80005378(2, -1, 3.0f);
    e->value1C0 = fn_80129D10(1, 4);
}

void fn_80166BE4(Ctl54F0 *e) {
    void (*handlers[7])(Ctl54F0 *, s32) = {
        fn_80166D78, fn_80167320, fn_801678A4, fn_80167FB0, fn_80168710, fn_80168C50, fn_80168D40,
    };
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj;
    s16 i;
    s16 count;

    switch (e->state) {
    case 0:
        obj = (GameEntity *)fn_800F47C8(-1, 7, 0xD8, 0, 0, 0.0f, 6178.0f, 2200.0f, 7882.0f, 0x202, 0);
        e->objE8 = obj;
        if (obj != NULL) {
            obj->timerB0 = 1000.0f;
        }
        e->state++;
        break;
    case 1:
        if (player->position184.z >= 8100.0f && player->position184.z <= 12450.0f) {
            lbl_803381B0->value1BB4 = 100.0f;
        } else {
            lbl_803381B0->value1BB4 = 0.0f;
        }
        break;
    }
    count = 7;
    for (i = 0; i < count; i++) {
        if (!(GATES(e)[(i >> 5) + 0x66] & (0x80000000u >> (i & 31)))) {
            handlers[i](e, i);
        }
    }
}

void fn_80166D78(Ctl54F0 *e, s32 index) {
    SpawnDesc tableA[2] = {
        {-1, 0x6B707, 0, 0, 0, 0, 0.0f, 0.0f, 300.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0, 0, 0.0f, 0.0f, -150.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableB[2] = {
        {-1, 0x6B707, 9, 0, 0, 0, 0.0f, 200.0f, 100.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 9, 0, 0, 0, 0.0f, 200.0f, -100.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableC[3] = {
        {-1, 0x6B707, 0xF, 0, 0, 0, 0.0f, 0.0f, 100.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 0, 0, 0, 0.0f, 0.0f, 250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 0, 0, 0, 0.0f, 0.0f, -100.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableD[3] = {
        {-1, 0x6B707, 0xF, 0, 0, 0, 0.0f, 0.0f, 100.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 1, 0, 0, 0.0f, 0.0f, 250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 2, 0, 0, 0.0f, 0.0f, -100.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableE[2] = {
        {-1, 0x6B707, 0x81, 0, 0, 0, 0.0f, 0.0f, 100.0f, 0x100111, 0},
        {-1, 0x6B707, 0x81, 0, 0, 0, 0.0f, 0.0f, -250.0f, 0x100111, 0},
    };
    SpawnGroup groups[5] = {{2, tableA}, {2, tableB}, {3, tableC}, {3, tableD}, {2, tableE}};
    WaveParams waves[5] = {
        {3, index, 3, 3, 10, 0, 1, 2},
        {3, index, 2, 2, 20, 0, 1, 1},
        {3, index, 3, 4, 20, 0, 1, 1},
        {3, index, 3, 4, 20, 0, 1, 1},
        {3, index, 2, 2, 20, 0, 1, 1},
    };
    void *found;

    if (U32AT(lbl_803381B0, 0xC58) & 0x40000000) {
        return;
    }
    if (U32AT(lbl_803381B0, 0xC5C) & 0x40000000) {
        return;
    }
    switch (e->sub) {
    case 0:
        if (S8AT(lbl_803381B0, 0xF1) > 1) {
            fn_8018D1FC(e, 1, &waves[0], &groups[0], 0);
        } else {
            fn_8018D1FC(e, 2, &waves[0], &groups[0], 0);
        }
        if (e->steps[index] > 2) {
            found = fn_8009F844(0);
            if (found == NULL) {
                e->steps[index] = 0;
                e->valueD4 = 0;
                e->sub = 2;
            }
        }
        break;
    case 2:
        if (fn_8009F844(0) == NULL) {
            if (S8AT(lbl_803381B0, 0xF1) > 1) {
                fn_8018D1FC(e, 1, &waves[3], &groups[3], 0);
            } else {
                fn_8018D1FC(e, 1, &waves[2], &groups[2], 0);
            }
            if (e->valueD4 != 0) {
                e->valueD4 = 0;
                e->sub++;
            }
        }
        break;
    case 3:
        if (S8AT(lbl_803381B0, 0xF1) > 1) {
            found = fn_8009F844(0xF);
            if (found == NULL) {
                fn_8018D1FC(e, 1, &waves[4], &groups[4], 0);
                if (e->valueD4 != 0) {
                    e->valueD4 = 0;
                    e->sub++;
                }
            }
        }
        break;
    }
}

void fn_80167320(Ctl54F0 *e, s32 index) {
    GameEntity *a = e->objE0;
    GameEntity *b = e->objE4;
    s16 i;
    s32 step = e->steps[index];

    /* Matching aid, not original source: the original schedules the load of
     * objE4 ahead of the first compare, which needs one more instruction
     * between the step load and that compare than plain C produces. */
    __asm__("" : "=r"(step) : "0"(step));
    switch (step) {
    case 0:
        if (!(U32AT(lbl_803381B0, 0x144) & 0x40000000) && (U32AT(lbl_803381B0, 0xAB0) & 0x40000000)) {
            fn_8012A478();
            e->steps[index]++;
        }
        break;
    case 1:
        if (fn_8012A4B0() != 0) {
            fn_8012A368(0);
            fn_8018A344(3, 3);
            fn_8009FEC0(0x17, 3, 6);
            fn_8009FEC0(0x64, 3, 6);
            fn_8009FEC0(0x65, 3, 6);
            fn_8009FEC0(0x66, 3, 6);
            fn_8009FEC0(0x67, 3, 6);
            fn_8009FEC0(0x68, 3, 6);
            fn_8009FEC0(0x69, 3, 6);
            fn_8009FEC0(0x57, 3, 6);
            fn_8009FEC0(0x2F, 3, 6);
            fn_8009FEC0(0, 3, 6);
            fn_8009FEC0(0xD8, 4, 6);
            fn_8009FEC0(0xD7, 4, 6);
            e->timer = 0;
            for (i = 0; (u32)i < U32AT(lbl_803381B0, 0x38); i++) {
                b = (GameEntity *)((u8 *)PTRAT(lbl_803381B0, 4) + i * 0x1270);
                if (b->flags8C & 1) {
                    if (b->state94 == 0 || b->state94 == 9 || b->state94 == 0xF) {
                        b->flags178 |= 0x10000;
                    }
                }
            }
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2766.0f, 70.0f, 986.0f, -0.31f, 5.84f, 340.0f);
            e->objE0 = (GameEntity *)fn_800F47C8(-1, 7, 0xD8, 0, 0, 0.0f, 2766.0f, -100.0f, 986.0f, 0x202, 0);
            fn_80005378(2, 100, 20.0f);
            e->steps[index]++;
        }
        break;
    case 2:
        if (++e->timer > 50) {
            F32AT(lbl_803381B0, 0x1AF8) = a->transform.position.y;
            a->transform.position.y += 20.0f;
            if (a->transform.position.y >= 1200.0f) {
                fn_8009F65C(1);
                e->steps[index]++;
            }
        }
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(3373.0f, 90.0f, 2242.0f, 0.04f, 3.98f, 590.0f);
        b = fn_8009F3C4(-1, 0x6B707, 0x17, 0, 0xFF, 3.14159274f, 0.0f, 0.0f, 5600.0f, 0x300201, 0xFF, 0);
        e->obj = b;
        fn_800FE8D8(b, 6, 1, 0, 0);
        b = fn_8009F3C4(-1, 0x6B707, 0, 0, 0xFF, 3.14159274f, 0.0f, 0.0f, 4992.0f, 0x100201, 0xFF, 0);
        e->objDC = b;
        fn_800FE8D8(b, 1, 0x18, 0, 0);
        b->valueFAC = 1;
        b->flags178 |= 0x10000;
        e->timer = 0;
        e->steps[index]++;
        break;
    case 4:
        b = e->obj;
        if (b->position184.z <= 5500.0f) {
            b->position184.z = 5500.0f;
            e->timer = 0;
            e->steps[index]++;
        }
        break;
    case 5:
        if (e->timer++ > 60) {
            fn_800FE8C0(e->obj, 1, 3);
            e->timer = 0;
            e->steps[index]++;
        }
        break;
    case 6:
        if (e->timer++ > 180) {
            e->objE4 = (GameEntity *)fn_800F47C8(-1, 7, 0xD8, 0, 0, 0.0f, 3276.0f, 1200.0f, 3027.0f, 0x202, 0);
            U32AT(lbl_803381B0, 0xC5C) |= 0x40000000;
            fn_8018A744(e, 1);
            e->steps[index]++;
        }
        break;
    case 7:
        if (U32AT(lbl_803381B0, 0x144) & 0x40000000) {
            a->transform.position.y -= 5.0f;
            b->transform.position.y -= 5.0f;
            if (b->transform.position.y <= -300.0f) {
                fn_8019C7CC(a);
                fn_8019C7CC(b);
                GATES(e)[(index >> 5) + 0x66] |= 0x80000000u >> (index & 31);
            }
        }
        break;
    }
}

void fn_801678A4(Ctl54F0 *e, s32 index) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 rot = {0.0f, 3.14159274f, 0.0f};
    GameEntity *objDC = e->objDC;
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj = e->obj;

    if ((u16)e->steps[index] >= 2 && (u16)e->steps[index] <= 5) {
        if (fn_8018AC50(e, NULL, &rot) != 0) {
            e->steps[index] = 7;
        }
    }
    switch (e->steps[index]) {
    case 0:
        if (!(U32AT(lbl_803381B0, 0x144) & 0x20000000) && (U32AT(lbl_803381B0, 0xAB0) & 0x20000000)) {
            fn_8012A478();
            e->steps[index]++;
        }
        break;
    case 1:
        if (fn_8012A4B0() != 0) {
            fn_8012A368(4);
            fn_8018A344(1, 3);
            fn_800F93A4(player, 0x77, 0, 1, 6);
            fn_8009FEC0(0x97, 3, 6);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2829.0f, 230.0f, 4442.0f, 0.67f, 4.78f, 310.0f);
            fn_8009F65C(1);
            obj = fn_8009F3C4(-1, 0x6B707, 0x97, 0, 0xFF, 4.71238899f, 1560.0f, 2820.0f, 7100.0f, 0x300201, 0xFF, 0);
            e->obj = obj;
            e->objDC = (GameEntity *)fn_800F47C8(-1, 7, 0xD8, 0, 0, 0.0f, 3290.0f, 1200.0f, 2970.0f, 0x202, 0);
            fn_800FE8D8(obj, 6, 1, 0, 0);
            obj->flags7A8 |= 0x20;
            e->timer = 0;
            e->steps[index]++;
        }
        break;
    case 2:
        if (++e->timer > 50) {
            u8 *overlay = (u8 *)lbl_80338248;

            U32AT(overlay, 0) |= 1;
            fn_8019D768(obj->vector19C, (GameVec3 *)(overlay + 4));
            lbl_803381B0->flagsA98 |= 0x100;
        }
        if (e->timer > 110) {
            e->timer = 0;
            lbl_803381B0->flagsA98 &= ~0x100;
            e->steps[index]++;
        }
        break;
    case 3:
        VECAT(obj, 0x7AC) = obj->target7B8 = VECAT(obj, 0x7C4) = obj->position184;
        obj->target7B8.x = 1260.0f;
        obj->target7B8.y = 1300.0f;
        obj->value7C4 = -1000.0f;
        obj->value7C8 = 500.0f;
        e->rateA8 = 0.01f;
        e->timer = 0;
        e->steps[index]++;
        break;
    case 4:
        obj->position184.y = bezier(e->progressB0, obj->angle7B0, obj->target7B8.y, obj->value7C8);
        obj->position184.x = bezier(e->progressB0, obj->value7AC, obj->target7B8.x, obj->value7C4);
        obj->transform.position.z += 2.0f;
        e->progressB0 += e->rateA8 * step;
        if (e->progressB0 > 1.0f) {
            F32AT(obj, 0x194) = 0.0f;
            obj->position184.z = 7000.0f;
            obj->position184.y = 720.0f;
            obj->position184.x = 0.0f;
            F32AT(player, 0x194) = 3.65f;
            e->timer = 0;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(3321.0f, 200.0f, 4266.0f, 0.25f, 5.45f, 660.0f);
            e->steps[index]++;
        }
        break;
    case 5:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(3306.0f, 190.0f, 4251.0f, 0.28f, 5.45f, 410.0f);
        {
            Game *game = lbl_803381B0;

            F32AT(game, 0x1C00) = F32AT(game, 0x1BFC) = 2.0f;
            game->flagsA78 |= 0x8000000;
            if (obj->position184.y < 400.0f) {
                U32AT(game, 0xC5C) |= 0x20000000;
            }
        }
        obj->position184.y -= 3.0f;
        if (obj->position184.y < 200.0f) {
            e->timer = 0;
            e->steps[index]++;
        }
        break;
    case 6:
        if (++e->timer > 30) {
            e->steps[index] = 7;
        }
        break;
    case 7:
        {
            Game *game = lbl_803381B0;

            U32AT(game, 0xC5C) |= 0x20000000;
            U32AT(game, 0xAC0) &= ~0x1000;
            game->flagsA98 &= ~0x100;
        }
        fn_800FE8C0(obj, 1, 0);
        obj->flags7A8 &= ~0x20;
        F32AT(obj, 0x194) = 0.0f;
        obj->position184.x = 0.0f;
        obj->position184.y = 300.0f;
        obj->position184.z = 6900.0f;
        F32AT(player, 0x194) = 3.14159274f;
        player->angle2EC = 3.14159274f;
        fn_8018A744(e, 0);
        e->steps[index]++;
        break;
    case 8:
        if (fn_8009F7C4(0x97) != 0) {
            fn_8009F3C4(0, 0x6B707, 0x75, 0, 0xFF, 0.0f, 0.0f, player->position184.y + 500.0f, 7350.0f, 0x1202, 0xFF, player->group794);
            e->steps[index]++;
        }
        break;
    case 9:
        if (U32AT(lbl_803381B0, 0x144) & 0x20000000) {
            objDC->transform.position.y -= 5.0f;
            if (objDC->transform.position.y <= -300.0f) {
                fn_8019C7CC(objDC);
                GATES(e)[(index >> 5) + 0x66] |= 0x80000000u >> (index & 31);
            }
        }
        break;
    }
}

void fn_80167FB0(Ctl54F0 *e, s32 index) {
    SpawnDesc tableA[3] = {
        {-1, 0x6B707, 0, 0, 0, 2, 0.0f, 50.0f, 200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0, 2, 0.0f, 80.0f, 250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0, 2, 0.0f, -10.0f, -100.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableB[3] = {
        {-1, 0x6B707, 0xF, 0, 0, 2, 0.0f, 50.0f, 200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 0, 0, 2, 0.0f, 80.0f, 250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 0, 0, 2, 0.0f, -10.0f, -100.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableC[2] = {
        {-1, 0x6B707, 0xB, 0, 0, 2, 0.0f, 100.0f, 250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xB, 0, 0, 2, 0.0f, 0.0f, -100.0f, 0x100111, 0xFF},
    };
    SpawnGroup groupsA[4] = {{8, tableA}, {5, tableB}, {2, tableC}, {2, &tableC[2]}};
    WaveParams wavesA[4] = {
        {6, index, 4, 6, 30, 0, 1, 2},
        {6, index, 3, 3, 30, 0, 1, 2},
        {6, index, 0, 0, 0, 0, 1, 1},
        {6, 2, 0, 0, 0, 0, 1, 2},
    };
    SpawnDesc tableD[6] = {
        {-1, 0x6B707, 0xF, 0, 0, 2, 0.0f, 50.0f, 200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0x81, 0, 0, 2, 0.0f, -10.0f, -200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 0, 0, 2, 0.0f, 80.0f, 250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0x81, 0, 0, 2, 0.0f, 80.0f, 350.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 0, 0, 2, 0.0f, -10.0f, -100.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0x81, 0, 0, 2, 0.0f, 50.0f, 300.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableE[3] = {
        {-1, 0x6B707, 0xB, 0, 0, 2, 0.0f, 50.0f, 200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xB, 0, 0, 2, 0.0f, 80.0f, 250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xB, 0, 0, 2, 0.0f, -10.0f, -100.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableF[4] = {
        {-1, 0x6B707, 0x81, 0, 0, 2, 0.0f, 100.0f, 200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0x81, 0, 0, 2, 0.0f, 0.0f, -100.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 1, 0, 2, 0.0f, 150.0f, 250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 2, 0, 2, 0.0f, 0.0f, -200.0f, 0x100111, 0xFF},
    };
    SpawnGroup groupsB[3] = {{6, tableD}, {3, tableE}, {4, tableF}};
    WaveParams wavesB[3] = {
        {6, index, 4, 6, 30, 0, 0x1009, 2},
        {6, index, 2, 3, 30, 0, 1, 2},
        {6, index, 0, 0, 0, 0, 1, 1},
    };
    void *found;
    void *other;
    s32 done;

    switch (e->phase) {
    case 0:
        if (!(U32AT(lbl_803381B0, 0x144) & 0x4000000) && (U32AT(lbl_803381B0, 0xAB0) & 0x2000000)) {
            fn_8018B180(0xF00, 1);
            U32AT(lbl_803381B0, 0xC5C) |= 0x4000000;
            e->valueD4 = 0;
            e->phase++;
        }
        break;
    case 1:
        if (S8AT(lbl_803381B0, 0xF1) <= 1) {
            fn_8018D1FC(e, 1, &wavesA[0], &groupsA[0], 0);
        } else {
            fn_8018D1FC(e, 1, &wavesB[0], &groupsB[0], 0);
        }
        if (e->steps[index] > 5) {
            /* The two resets below are dead, but the match needs them: they
             * change the instruction count seen by global CSE, and with it
             * which of four equal-priority address temporaries gets which
             * register. */
            found = NULL;
            other = NULL;
            done = 0;
            if (S8AT(lbl_803381B0, 0xF1) <= 1) {
                if (fn_8009F844(0) == NULL) {
                    done = 1;
                }
            } else {
                found = fn_8009F844(0xF);
                other = fn_8009F844(0x81);
                if (found == NULL && other == NULL) {
                    done = 1;
                }
            }
            if (done) {
                e->steps[index] = 0;
                e->valueD4 = 0;
                e->phase++;
            }
        }
        break;
    case 2:
        if (S8AT(lbl_803381B0, 0xF1) <= 1) {
            fn_8018D1FC(e, 1, &wavesA[1], &groupsA[1], 0);
        } else {
            fn_8018D1FC(e, 1, &wavesB[1], &groupsB[1], 0);
        }
        if (e->steps[index] > 2) {
            found = NULL;
            if (S8AT(lbl_803381B0, 0xF1) <= 1) {
                found = fn_8009F844(0xF);
            } else {
                found = fn_8009F844(0xB);
            }
            if (found == NULL) {
                e->steps[index] = 0;
                e->valueD4 = 0;
                e->phase++;
            }
        }
        break;
    case 3:
        if (S8AT(lbl_803381B0, 0xF1) <= 1) {
            fn_8018D1FC(e, 1, &wavesA[2], &groupsA[2], 0);
        } else {
            fn_8018D1FC(e, 1, &wavesB[2], &groupsB[2], 0);
        }
        if (e->valueD4 != 0) {
            GATES(e)[(index >> 5) + 0x66] |= 0x80000000u >> (index & 31);
            e->phase++;
        }
        break;
    case 4:
        break;
    }
}

void fn_80168710(Ctl54F0 *e, s32 index) {
    GameVec3 offset = {0.0f, 100.0f, 200.0f};
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj = e->obj;
    void *found;
    void *other;
    s32 done;

    switch (e->steps[index]) {
    case 0:
        if (U32AT(lbl_803381B0, 0xC58) & 0x4000000) {
            if (GATES(e)[((index - 1) >> 5) + 0x66] & (0x80000000u >> ((index - 1) & 31))) {
                e->steps[index]++;
            }
        }
        break;
    case 1:
        done = 0;
        if (S8AT(lbl_803381B0, 0xF1) <= 1) {
            if (fn_8009F844(0xB) == NULL) {
                done = 1;
            }
        } else {
            found = fn_8009F844(0x81);
            other = fn_8009F844(0xF);
            if (found == NULL && other == NULL) {
                done = 1;
            }
        }
        if (done) {
            if (U32AT(lbl_803381B0, 0xAB0) & 0x800) {
                fn_8012A478();
                e->steps[index]++;
                e->waitA0 = 0;
            }
        }
        break;
    case 2:
        if (U32AT(lbl_803381B0, 0xAB0) & 0x800) {
            e->waitA0++;
        }
        if (e->waitA0 > 60) {
            if (fn_8012A4B0() != 0) {
                fn_8018A344(1, 3);
                player->angle2EC = 0.0f;
                F32AT(player, 0x194) = 0.0f;
                fn_8009FEC0(0, 3, 4);
                fn_8009FEC0(9, 3, 4);
                fn_8009FEC0(0xE, 3, 4);
                fn_8009FEC0(0x52, 3, 4);
                fn_8009FEC0(0x55, 3, 4);
                fn_8009FEC0(0xB, 3, 4);
                fn_8009FEC0(0xA7, 3, 4);
                fn_8009FEC0(0xF, 3, 4);
                fn_8009FEC0(0x81, 3, 4);
                fn_8009FEC0(0x7F, 3, 4);
                fn_8009FEC0(0x8D, 3, 4);
                fn_8009FEC0(0x7E, 3, 4);
                fn_8009FEC0(0x97, 3, 6);
                fn_8009FEC0(0xD7, 4, 6);
                fn_8009FEC0(0xD8, 4, 6);
                fn_8009F65C(1);
                if (player->referenceY != player->position184.y) {
                    fn_800F93A4(player, 5, 0, 0, 10);
                } else {
                    fn_800F93A4(player, 0x77, 0, 1, 6);
                }
                e->phase++;
                e->steps[index]++;
            }
        }
        break;
    case 3:
        player->value7EC += 0.8f;
        if (player->position184.y <= player->referenceY) {
            u8 *game;

            fn_8012A368(5);
            fn_800F93A4(player, 0x77, 0, 1, 6);
            fn_800067D0(player->group794, player->flags8C & 0x80000, &player->position184, (GameVec3 *)((u8 *)player + 0x190), &offset, &offset, NULL, 0);
            fn_800050EC(0, 0, 1);
            fn_80003480();
            PSVECAdd((GameVec3 *)((u8 *)lbl_803381B0 + 0x1AF4), &player->vector19C, (GameVec3 *)((u8 *)lbl_803381B0 + 0x1AF4));
            PSVECAdd((GameVec3 *)((u8 *)lbl_803381B0 + 0x1B00), &player->vector19C, (GameVec3 *)((u8 *)lbl_803381B0 + 0x1B00));
            game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1B2C) = 209.999985f;
            F32AT(game, 0x1B30) = 110.0f;
            F32AT(game, 0x1B10) -= 0.34906587f;
            F32AT(game, 0x1B24) = 700.0f;
            obj = fn_8009F3C4(-1, 0x6B707, 0x97, 0, 0xFF, 3.14159274f, 0.0f, player->position184.y + 1000.0f, player->position184.z + 400.0f, 0x300201, 0xFF, 0);
            e->obj = obj;
            fn_800FE8D8(obj, 6, 1, 0, 0);
            obj->flags7A8 |= 0x20;
            e->timer = 0;
            e->steps[index]++;
        }
        break;
    case 4:
        obj->position184.y -= 3.0f;
        if (obj->position184.y < obj->referenceY + 150.0f) {
            e->steps[index]++;
        }
        break;
    case 5:
        fn_800FE8C0(obj, 1, 0);
        obj->flags7A8 &= ~0x20;
        F32AT(player, 0x194) = 0.0f;
        player->angle2EC = 0.0f;
        GATES(e)[(index >> 5) + 0x66] |= 0x80000000u >> (index & 31);
        fn_8018A744(e, 0);
        break;
    }
}

void fn_80168C50(Ctl54F0 *e, s32 index) {
    GameEntity *obj = e->objE8;

    switch (e->steps[index]) {
    case 0:
        if (U32AT(lbl_803381B0, 0x144) & 0x4000000) {
            e->steps[index]++;
        }
        break;
    case 1:
        if (obj != NULL && obj->state94 == 0xD8) {
            obj->transform.position.y -= 3.0f;
            if (obj->transform.position.y < 800.0f) {
                e->steps[index]++;
            }
        }
        break;
    case 2:
        fn_8019C7CC(obj);
        GATES(e)[(index >> 5) + 0x66] |= 0x80000000u >> (index & 31);
        break;
    }
}

void fn_80168D40(Ctl54F0 *e, s32 index) {
    if ((U32AT(lbl_803381B0, 0xC58) & 0x20000000) && fn_8009F844(0x97) == NULL) {
        U32AT(lbl_803381B0, 0xAC0) |= 0x1000;
    }
}

int fn_800EA708(GameEntity **entities, u32 flags, int limit);
void fn_8018D8C0(GameEntity *, s32);
u32 *fn_8000583C(s32, f32, f32, f32, f32, f32);
extern void (*lbl_80244C74[])(Ctl54F0 *);

#define PI 3.14159274f

void fn_80168D8C(Ctl54F0 *e) {
    GameEntity *obj;

    switch (e->state) {
    case 0:
        if (U32AT(lbl_803381B0, 0x144) & 0x10000000) {
            lbl_803381B0->flagsA90 |= 0xC0000000;
        }
        e->state++;
        break;
    case 1:
        if ((lbl_803381B0->flagsA90 & 0x80008000) == 0x80000000) {
            lbl_803381B0->flagsA90 |= 0x8000;
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 1, 9, 0.0f, 0.0f, -5078.0f, 29200.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 1, 9, PI, 0.0f, -5440.0f, 29660.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 1, 9, PI, 0.0f, -5250.0f, 29800.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 1, 9, 0.0f, 0.0f, -5200.0f, 30000.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 1, 9, PI, 0.0f, -5240.0f, 30200.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 1, 9, 0.0f, 0.0f, -5160.0f, 30400.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 180.0f;
            }
        }
        if ((lbl_803381B0->flagsA90 & 0x40004000) == 0x40000000) {
            lbl_803381B0->flagsA90 |= 0x4000;
            fn_8009F3C4(-1, 0x10140007, 0xC1, 0, 10, 0.0f, 0.0f, -4770.0f, 32660.0f, 0x1000202, 0xFF, 0);
            fn_8009F3C4(-1, 0x10140007, 0xC1, 0, 10, 0.0f, 0.0f, -4200.0f, 32660.0f, 0x1000202, 0xFF, 0);
            fn_8009F3C4(-1, 0x10140007, 0xC1, 0, 10, 0.0f, 0.0f, -3700.0f, 32660.0f, 0x1000202, 0xFF, 0);
            obj = fn_8009F3C4(-1, 0x10140007, 0x8A, 3, 10, 0.0f, 0.0f, -5200.0f, 31200.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                F32AT(obj, 0x218) = 0.01f;
                obj->timer9D4 = 180.0f;
            }
            obj = fn_8009F3C4(-1, 0x10140007, 0x8A, 3, 10, 0.0f, 0.0f, -5200.0f, 31800.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                F32AT(obj, 0x218) = 0.01f;
                obj->timer9D4 = 0.0f;
            }
            obj = fn_8009F3C4(-1, 0x10140007, 0x8A, 3, 10, 0.0f, 0.0f, -5200.0f, 32400.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                F32AT(obj, 0x218) = 0.01f;
                obj->timer9D4 = 180.0f;
            }
            obj = fn_8009F3C4(-1, 0x10140007, 0xA6, 3, 10, 0.0f, 0.0f, -5200.0f, 33000.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                F32AT(obj, 0x218) = 0.01f;
                obj->timer9D4 = 0.0f;
            }
            obj = fn_8009F3C4(-1, 0x10140007, 0x8A, 3, 10, 0.0f, 0.0f, -4000.0f, 33600.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                F32AT(obj, 0x218) = 0.01f;
                obj->timer9D4 = 180.0f;
            }
            obj = fn_8009F3C4(-1, 0x10140007, 0xA6, 0, 10, 0.0f, 0.0f, -4000.0f, 36100.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                F32AT(obj, 0x218) = 0.01f;
                obj->timer9D4 = 0.0f;
            }
            obj = fn_8009F3C4(-1, 0x10140007, 0x8A, 0, 10, 0.0f, 0.0f, -4500.0f, 35050.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                F32AT(obj, 0x218) = 0.01f;
                obj->timer9D4 = 180.0f;
                obj->flagsA14 |= 0x20000000;
                F32AT(obj, 0x9F0) = -3800.0f;
            }
            obj = fn_8009F3C4(-1, 0x10140007, 0xA6, 0, 10, 0.0f, 0.0f, -3100.0f, 35050.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                F32AT(obj, 0x218) = 0.01f;
                obj->timer9D4 = 180.0f;
                obj->flagsA14 |= 0x10000000;
                F32AT(obj, 0x9F4) = -3600.0f;
                obj->flags8C |= 0x40;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 2, 10, 0.0f, 10.0f, -3950.0f, 35400.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
                S16AT(obj, 0xA2) = 16;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 2, 10, PI, 0.0f, -3800.0f, 35600.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
                S16AT(obj, 0xA2) = 16;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 2, 10, 0.0f, 0.0f, -3900.0f, 35800.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
                S16AT(obj, 0xA2) = 16;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 2, 10, 0.0f, 0.0f, -5100.0f, 36300.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
                S16AT(obj, 0xA2) = 15;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 2, 10, PI, 0.0f, -5000.0f, 36600.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
                S16AT(obj, 0xA2) = 15;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 2, 10, 0.0f, 0.0f, -5050.0f, 36900.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
                S16AT(obj, 0xA2) = 15;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 2, 10, PI, 0.0f, -5020.0f, 37200.0f, 0x1000202, 0);
            if (obj != NULL) {
                obj->timerB0 = 100.0f;
                S16AT(obj, 0xA2) = 15;
            }
        }
        if ((lbl_803381B0->flagsA90 & 0x102000) == 0x100000) {
            lbl_803381B0->flagsA90 |= 0x2000;
            if (S8AT(lbl_803381B0, 0xF1) > 1) {
                obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 3, 11, PI, 0.0f, -4953.0f, 37600.0f, 0x1000202, 0);
                if (obj != NULL) {
                    obj->timerB0 = 100.0f;
                }
                obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 3, 11, 0.0f, 0.0f, -4655.0f, 37700.0f, 0x1000202, 0);
                if (obj != NULL) {
                    obj->timerB0 = 100.0f;
                }
                obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 3, 11, 0.0f, 0.0f, -4645.0f, 38190.0f, 0x1000202, 0);
                if (obj != NULL) {
                    obj->timerB0 = 100.0f;
                }
                obj = (GameEntity *)fn_800F47C8(-1, 0x40003, 0x75, 3, 11, PI, 0.0f, -4976.0f, 38390.0f, 0x1000202, 0);
                if (obj != NULL) {
                    obj->timerB0 = 100.0f;
                }
            }
        }
        break;
    }
}

void fn_80169848(Ctl54F0 *e) {
    GameEntity *list[256];
    GameEntity *obj;
    s16 i;
    s32 count;

    switch (e->state) {
    case 0:
        e->state++;
        break;
    case 1:
        if (U32AT(lbl_803381B0, 0xAB0) & 0x20000) {
            count = fn_800EA708(list, 0x22003, 0x20100080);
            for (i = 0; i < count; i++) {
                obj = list[i];
                if (obj->state97 == 1 || obj->state97 == 3) {
                    if (!(lbl_803381B0->flagsA90 & 0x40000000)) {
                        fn_8018D8C0(obj, -1);
                        fn_8018D8C0(obj, 0x11);
                        fn_8018D8C0(obj, 0x12);
                    }
                    if (!(lbl_803381B0->flagsA90 & 0x100000)) {
                        fn_8018D8C0(obj, 12);
                        fn_8018D8C0(obj, 15);
                        fn_8018D8C0(obj, 16);
                    }
                }
            }
        }
        break;
    }
}

void fn_80169964(Ctl54F0 *e) {
    lbl_80244C74[e->state](e);
}

void fn_8016999C(Ctl54F0 *e) {
    GameEntity *obj;
    u32 *flags;

    switch (e->sub) {
    case 0:
        obj = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xC6, 0, 0xFF, 0.0f, -150.0f, -5100.0f, 37454.0f, 0x1000202, 0);
        e->obj = obj;
        flags = fn_8000583C(0, obj->position184.z, 1000.0f, 1000.0f, obj->position184.y + 500.0f,
                            obj->position184.y - 500.0f);
        U32AT(obj, 0x780) = (u32)flags;
        obj->valueA4 = obj->position184.y;
        obj->position184.y += 450.0f;
        *flags &= ~2;
        e->sub = 0;
        e->state++;
        break;
    }
    if (U32AT(lbl_803381B0, 0x144) & 0x8000000) {
        fn_8019CF9C(e);
    }
}

/* The object at entity+0x780 is a struct: a plain u32 pointer gives another register order. */
typedef struct {
    u32 flags;
} Handle780;
int fn_80129E1C(GameEntity *entity, int sound, int b);
GameEntity *fn_800F4A80(s32, s32);
void fn_801A8898(s32);
void fn_801A8904(s32);
void fn_800E2A5C(s32);
void fn_80005490(s32);
void fn_8018F640(Ctl54F0 *, s32, s32, s32, s32, f32, f32, f32);

void fn_80169A9C(Ctl54F0 *e) {
    GameEntity *obj = e->obj;

    switch (e->sub) {
    case 0:
        if (lbl_803381B0->flagsAB0 & 0x400) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            fn_8009FEC0(0x89, 3, 6);
            fn_8009FEC0(0xBE, 4, 6);
            fn_8009FEC0(0xD8, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(13388.0f, -5080.0f, 14662.0f, 0.04f, 7.16f, 750.0f);
            fn_80129E1C(obj, 0, 0);
            fn_8012A478();
            e->sub++;
        }
        break;
    case 1:
        if (fn_8012A4B0() != 0) {
            fn_8012A368(1);
            e->sub++;
        }
        break;
    case 2:
        obj->position184.y -= 10.0f;
        if (obj->position184.y <= obj->valueA4) {
            obj->position184.y = obj->valueA4;
            fn_80005378(2, 20, 20.0f);
            fn_80129E1C(obj, 2, 0);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 3:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 30.0f) {
            ((Handle780 *)U32AT(obj, 0x780))->flags |= 2;
            lbl_803381B0->flagsAF0 |= 0x200000;
            lbl_803381B0->flagsA90 |= 0x100000;
            e->sub = 0;
            e->state++;
        }
        break;
    }
}

void fn_80169CB4(Ctl54F0 *e) {
    GameEntity *objE0 = e->objE0;
    GameEntity *obj = e->objDC;
    f32 step = lbl_803381B0->value52484;
    GameEntity *found;

    switch (e->sub) {
    case 0:
        obj = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xD8, 0, 0xFF, 0.0f, 0.0f, 1200.0f, 8005.0f, 0x202, 0);
        e->objDC = obj;
        if (obj != NULL) {
            obj->valueA4 = obj->transform.position.y;
            obj->scale80 = obj->value78 = 2.0f;
        }
        e->objE0 = fn_8009F3C4(-1, 0x40007, 0x89, 0, 11, 0.0f, obj->position184.x, obj->position184.y - -40.0f,
                               obj->position184.z, 0x202, 0xFF, 0);
        found = fn_800F4A80(0xD8, 1);
        if (found != NULL) {
            found->flags8C &= ~4;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8(3412.0f, 1064.0f, 4857.0f, 0.5f, 5.3f, 1820.0f);
        fn_801A8898(0);
        fn_801A8904(1);
        lbl_803381B0->flagsA70 |= 0x80000;
        e->handleD0 = fn_80005378(2, -1, 10.0f);
        e->valueA4 = 0.0f;
        e->sub++;
        break;
    case 1:
        e->valueA4 += step;
        if (e->valueA4 >= 10.0f) {
            fn_80005378(2, 30, 60.0f);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 2:
        obj->position184.y -= 20.0f;
        objE0->position184.y -= 20.0f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(3412.0f, 134.0f, 4857.0f, -0.76f, 6.3f, 1310.0f);
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.99f;
        e->valueA4 += step;
        if (e->valueA4 >= 60.0f) {
            e->u198.fade = fn_800E28FC(0x4000000, 0, 0xFF, 20, 0);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 3:
        obj->position184.y -= 20.0f;
        objE0->position184.y -= 20.0f;
        if (fn_800E2A20(e->u198.fade) != 0) {
            fn_800E2A5C(e->u198.fade);
            fn_800E28FC(0x14000000, 0xFF, 0, 20, 0);
            obj->position184.x = 0.0f;
            obj->position184.y = -3930.0f;
            obj->position184.z = 38044.0f;
            objE0->position184.x = 0.0f;
            objE0->position184.y = -3890.0f;
            objE0->position184.z = 38044.0f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(13944.0f, -4570.0f, 14868.0f, 0.99f, 7.02f, 1430.0f);
            lbl_803381B0->flagsA70 &= ~0x80000;
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 4:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(13944.0f, -4930.0f, 14868.0f, -0.96f, 5.8f, 820.0f);
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.99f;
        obj->position184.y -= 20.0f;
        objE0->position184.y -= 20.0f;
        if (obj->position184.y < -5240.0f) {
            obj->position184.y = -5240.0f;
            objE0->position184.y = -5200.0f;
            fn_80005490((s16)e->handleD0);
            fn_80005378(2, 20, 60.0f);
            obj->flags7A8 |= 0x80000000;
            objE0->flags7A8 |= 0x80000000;
            found = fn_800F4A80(0xD8, 1);
            if (found != NULL) {
                found->flags8C |= 4;
            }
            fn_8018F640(e, 4, 11, -3, 2, -5200.0f, 38046.0f, 3.14159274f);
            e->sub = 0;
            e->state++;
        }
        break;
    }
}

/* One 0x1270-byte entry of the array at Game+4 (count at Game+0x38). */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 pad91[0x94 - 0x91];
    u8 state94;
    u8 pad95[0x19C - 0x95];
    GameVec3 vector19C;
    u8 pad1A8[0x1270 - 0x1A8];
} Actor1270;

s32 fn_80189E50(s32, void *);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);
void fn_8012A1C0(s32);
void fn_800D75D4(s32);
extern void (*lbl_80244C84[])(Ctl54F0 *);

void fn_8016A1C4(Ctl54F0 *e) {
    fn_8018F640(e, 4, 11, -3, 2, -5200.0f, 38046.0f, 3.14159274f);
}

void fn_8016A20C(Ctl54F0 *e) {
    lbl_80244C84[e->state](e);
}

void fn_8016A244(Ctl54F0 *e) {
    GameEntity *obj;

    switch (e->sub) {
    case 0:
        obj = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xD8, 0, 0xFF, 0.0f, 0.0f, -5240.0f, 38044.0f, 0x202, 0);
        e->objDC = obj;
        if (obj != NULL) {
            obj->valueA4 = obj->transform.position.y;
            obj->scale80 = obj->value78 = 1.0f;
        }
        e->sub = 0;
        e->state++;
        break;
    }
}

void fn_8016A2EC(Ctl54F0 *e) {
    s16 i;
    Actor1270 *actor;

    if (e->sub == 0) {
        for (i = 0; (u32)i < U32AT(lbl_803381B0, 0x38); i++) {
            actor = &(*(Actor1270 **)((u8 *)lbl_803381B0 + 4))[i];
            if ((actor->flags8C & 3) == 3 && actor->state94 == 0x7E && actor->kind90 == 3 &&
                fn_80189E50(13, &actor->vector19C) != 0) {
                if (lbl_803381B0->flagsAA4 & 0x40000000) {
                    fn_80005378(2, 60, 40.0f);
                    e->limitAC = 20.0f;
                    e->progressB0 = 100.0f;
                } else {
                    fn_80005378(2, 20, 20.0f);
                    e->limitAC = 10.0f;
                    e->progressB0 = 20.0f;
                }
                fn_800FE8C0((GameEntity *)e, 2, 0);
                return;
            }
        }
    }
}

void fn_8016A420(Ctl54F0 *e) {
    GameEntity *obj = e->objDC;
    f32 step = lbl_803381B0->value52484;
    GameEntity *other = fn_8009F844(0x89);
    GameEntity *player = &lbl_802C6280;
    GameVec3 delta;

    switch (e->sub) {
    case 0:
        e->sub++;
        e->rateA8 = e->valueA4 = 0.0f;
        break;
    case 1:
        if (player->mode15B == 0) {
            obj->scale80 = obj->value78 = 2.0f;
            e->rateA8 += step * 0.5f;
            if (e->rateA8 > e->limitAC) {
                e->rateA8 = e->limitAC;
            }
            if (obj != NULL) {
                obj->position184.y += e->rateA8 * step;
            }
            if (other != NULL) {
                other->position184.y += e->rateA8 * step;
                delta.x = 0.0f;
                delta.y = other->transform.position.y - other->value260;
                delta.z = 0.0f;
                fn_800E9730(S32AT(other, 0x304), &delta, 0, 0);
            }
            e->valueA4 += step;
            if (e->valueA4 >= e->progressB0) {
                e->valueA4 = 0.0f;
                e->sub++;
            }
        }
        break;
    case 2:
        e->rateA8 -= step * 0.5f;
        if (e->rateA8 < -e->limitAC) {
            e->rateA8 = -e->limitAC;
        }
        if (obj != NULL) {
            obj->position184.y += e->rateA8 * step;
        }
        if (other != NULL) {
            other->position184.y += e->rateA8 * step;
        }
        if (obj->position184.y <= -5240.0f) {
            fn_80005378(2, 30, 30.0f);
            obj->position184.y = -5240.0f;
            other->position184.y = -5200.0f;
            fn_800FE8C0((GameEntity *)e, 1, 0);
            obj->scale80 = obj->value78 = 1.0f;
        }
        break;
    }
    if (lbl_803381B0->flagsAB0 & 0x100000) {
        fn_8018A344(1, 3);
        fn_8009FEC0(0xD8, 4, 6);
        lbl_803381B0->flagsA80 |= 0x2000000;
        fn_8012A1C0(0);
        fn_800D75D4(13);
        e->u198.fade = fn_800E28FC(0x4000000, 0, 0xFF, 20, 0);
        e->timer = 0;
        fn_800FE8C0((GameEntity *)e, 3, 0);
    }
}
