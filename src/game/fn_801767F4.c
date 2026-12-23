#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))

/* One 0x7C8-byte entry of the array at Game+0xC (count at Game+0x40). */
typedef struct Prop7C8 {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x7B8 - 0x90];
    u16 kind7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Prop7C8;

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub;
    u8 pad92[0x9C - 0x92];
    s16 timer;
    u8 pad9E[0xA4 - 0x9E];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0xD8 - 0xAC];
    GameEntity *objD8;
    GameEntity *objDC;
    GameEntity *objE0;
    GameEntity *objE4;
    GameEntity *objE8;
    GameEntity *objEC;
    struct Prop7C8 *props[4]; /* 0xF0 */
    u8 pad100[0x118 - 0x100];
    GameEntity *slots118[8];
} StageCtl;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x130];
    u32 flags130;
    u32 flags134;
    u32 flags138;
    u8 pad13C[0x144 - 0x13C];
    u32 flags144;
    u32 flags148[1];
    u8 pad14C[0xA74 - 0x14C];
    u32 flagsA74;
    u8 padA78[0xAF0 - 0xA78];
    u32 wordsAF0[1];
    u8 padAF4[0x1B20 - 0xAF4];
    f32 value1B20;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

typedef f32 Mtx[3][4];
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXMultVec(Mtx m, GameVec3 *src, GameVec3 *dst);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);

s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
void fn_8018AB50(void *o, f32 x, f32 y, f32 z, int a);
void fn_8018A744(void *e, int a);
s32 fn_8019CF9C(void *e);
s32 fn_8019C7CC(void *o);
void fn_8012A1C0(s32 index);
s32 fn_8012A200(int a);
void fn_8012A0E4(s32 index, s32 id);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s16, s16, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8012A368(s32);
s32 fn_8012A4FC(s32, s32);
s32 fn_800D7A54(void *);
void fn_8012A548(s32, s32);
s32 fn_8012A584(s32, s32);
s32 fn_8012A4B0(void);
void fn_800A0094(s32, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_80192DA8(GameEntity *, s32);
f32 fn_800EAC80(f32, f32, f32, f32);
f32 fn_800E9408(f32 current, f32 target, f32 maxStep);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
void fn_8010F614(GameEntity *, s32, s32, s32);

void fn_800EA618(void *, GameEntity *, int);
void *fn_8011C894(s32);
void fn_800FE8C0(void *, s32, s32);

/* One 0xA88-byte entry of the array at Game+8 (count at Game+0x3C). */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 state95;
    u8 pad96[0xA88 - 0x96];
} ActorA88;
s32 fn_80129D10(s32, s32);
#define S8AT(p, o) (*(s8 *)((u8 *)(p) + (o)))

int fn_80129E1C(GameEntity *entity, int sound, int b);

s32 fn_80005378(s32, s32, f32);
void fn_800D75D4(s32);
typedef struct {
    u32 flags;
} FlagWord;

void fn_8018B180(s32, s32);

void fn_8018A220(s32, s32, s32, f32, f32, f32);
void fn_8018D1FC(void *, s32, void *, void *, s32);
extern void (*lbl_802466D4[])(StageCtl *);
extern void (*lbl_802466F4[])(StageCtl *);
extern void (*lbl_80246700[])(StageCtl *);
extern u8 lbl_80247F44[];
extern u8 lbl_80247FD4[];
extern u8 lbl_802480AC[];
extern u8 lbl_802480B4[];

void fn_801767F4(StageCtl *e) {
    GameEntity *obj;

    switch (e->state) {
    case 0:
        obj = fn_8009F3C4(-1, 0x10140007, 0xA6, 3, 10, 0.0f, 0.0f, -15.0f, 16682.0f, 0x202, 0xFF, 0);
        if (obj != NULL) {
            obj->flagsA14 |= 0x10000000;
            F32AT(obj, 0x9F4) = -1200.0f;
        }
        e->valueA4 = 0.0f;
        e->state++;
        break;
    }
}

void fn_801768A0(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *other = e->objE0;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *fx;
    GameVec3 pos;
    GameVec3 offset;
    Mtx rotX;
    Mtx rotY;
    Mtx rot;

    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0:
        if (GAME_WORDS->flags138 & 0x40000000) {
            fn_8012A4FC(0, 11);
            fn_8019CF9C(e);
            return;
        }
        GAME_WORDS->flags138 |= 0x40000000;
        fn_8018A344(1, 3);
        fn_8009FEC0(0x92, 4, 6);
        fn_8009FEC0(0x93, 4, 6);
        fn_8009FEC0(8, 4, 6);
        fn_8009FEC0(0x85, 4, 6);
        fn_8009FEC0(0x86, 4, 6);
        fn_8009FEC0(0x82, 4, 6);
        fn_8009FEC0(0x83, 4, 6);
        fn_8009FEC0(0x84, 4, 6);
        fn_800A0094(0x295, 6);
        lbl_803381B0->flagsA70 &= ~8;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 1100.0f, -5470.0f, 0.23f, 4.71f, 1560.0f);
        e->state++;
        /* fall through */
    case 1:
        if (fn_800D7A54(e) != 0) {
            fn_800E28FC(0x14000000, 0xFF, 0, 20, 0);
            e->objD8 = (GameEntity *)fn_800F47C8(-1, 7, 0x92, 0, 0xFF, 0.0f, 0.0f, 0.0f, -5500.0f, 0x202, 0);
            e->objDC = (GameEntity *)fn_800F47C8(-1, 7, 0x93, 0, 0xFF, 0.0f, 0.0f, 0.0f, -5500.0f, 0x202, 0);
            other = (GameEntity *)fn_800F47C8(-1, 7, 8, 0, 0xFF, 2.51f, -1330.0f, 670.0f, -5236.0f, 0x202, 0);
            e->objE0 = other;
            fn_80192DA8(other, 1);
            player->flags8C &= ~4;
            player->flags8C &= ~0x40000;
            player->transform.position.x = -1330.0f;
            player->transform.position.y = 670.0f;
            player->transform.position.z = -5236.0f;
            player->transform.rotation.y = 2.51f;
            other->transform.position.x = 0.0f;
            other->transform.position.y = 0.0f;
            other->transform.position.z = 0.0f;
            other->transform.rotation.y = 0.0f;
            fn_8012A368(0);
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 2:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(0.0f, fn_800EAC80(1100.0f, -30.0f, e->valueA4, 120.0f), -5470.0f,
                    fn_800EAC80(0.23f, -0.55f, e->valueA4, 120.0f), 4.71f, 1560.0f);
        e->valueA4 += step;
        if (e->valueA4 >= 120.0f) {
            player->flags8C |= 4;
            player->transform.rotation.x = 0.488692224f;
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 3:
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = step * 20.0f;
        PSMTXRotRad(rotX, 'x', player->transform.rotation.x);
        PSMTXRotRad(rotY, 'y', player->transform.rotation.y);
        PSMTXConcat(rotY, rotX, rot);
        PSMTXMultVec(rot, &offset, &offset);
        PSVECAdd(&player->transform.position, &offset, &player->transform.position);
        player->transform.rotation.y -= step * 0.0139626348f;
        player->value78 -= 0.01f;
        player->value7C -= 0.01f;
        player->scale80 -= 0.01f;
        if (player->value78 < 0.01f) {
            player->value78 = 0.01f;
        }
        if (player->value7C < 0.01f) {
            player->value7C = 0.01f;
        }
        if (player->scale80 < 0.01f) {
            player->scale80 = 0.01f;
        }
        e->valueA4 += step;
        if (e->valueA4 >= 80.0f) {
            player->flags8C &= ~4;
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 4:
        e->valueA4 += step;
        if (e->valueA4 >= 20.0f) {
            pos = player->transform.position;
            fx = fn_800C513C(0x22C, 0, &pos);
            if (fx != NULL) {
                fn_800C52FC(fx, 0x8000, 0xF0, 0x10, 0, 0.96f, 10.0f, 0.0f, 0.0f);
                S16AT(fx, 0x226) = 6;
                U32AT(fx, 0x22C) = 0x40000;
            }
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 5:
        e->valueA4 += step;
        if (e->valueA4 >= 60.0f) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(618.0f, 550.0f, -167.0f, 0.22f, 5.69f, 2150.0f);
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 6:
        e->valueA4 += step;
        if (e->valueA4 >= 60.0f) {
            player->transform.position.x = 960.0f;
            player->transform.position.y = 1010.0f;
            player->transform.position.z = -510.0f;
            player->transform.rotation.x = 0.34906587f;
            player->transform.rotation.y = -1.54f;
            player->value78 = 1.0f;
            player->value7C = 1.0f;
            player->scale80 = 1.0f;
            player->flags8C |= 4;
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 7:
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = step * 30.0f;
        PSMTXRotRad(rotX, 'x', player->transform.rotation.x);
        PSMTXRotRad(rotY, 'y', player->transform.rotation.y);
        PSMTXConcat(rotY, rotX, rot);
        PSMTXMultVec(rot, &offset, &offset);
        PSVECAdd(&player->transform.position, &offset, &player->transform.position);
        player->transform.rotation.y += step * 0.0261799395f;
        if (player->transform.rotation.y >= 0.0f) {
            fn_80192DA8(other, 0);
            player->transform.rotation.x = 0.0f;
            player->transform.rotation.z = 0.0f;
            player->flags8C &= ~0x40000;
            fn_800F93A4(player, 6, 0, 0, 6);
            player->value7EC = 34.0f;
            e->valueA4 = 0.0f;
            e->valueA8 = 2150.0f;
            e->state++;
        }
        break;
    case 8:
        lbl_803381B0->flagsA80 &= ~0xC0000;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = step * 30.0f;
        PSMTXRotRad(rotX, 'x', other->transform.rotation.x);
        PSMTXRotRad(rotY, 'y', other->transform.rotation.y);
        PSMTXConcat(rotY, rotX, rot);
        PSMTXMultVec(rot, &offset, &offset);
        PSVECAdd(&other->transform.position, &offset, &other->transform.position);
        other->transform.rotation.x += fn_800E9408(other->transform.rotation.x, 0.0f, step * 0.00872664619f);
        if (player->value7EC < 0.0f) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(-97.0f, 65.0f, 557.0f, 0.06f, 5.69f, 250.0f);
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.9f;
        }
        if (player->transform.position.y <= player->referenceY) {
            fn_800F93A4(player, 1, 0, 0, 6);
            fn_8012A1C0(0);
            other->flags8C &= ~4;
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 9:
        e->valueA4 += step;
        if (e->valueA4 >= 120.0f && fn_8012A200(0) != 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-97.0f, 65.0f, 557.0f, 0.12f, 3.7f, 470.0f);
            fn_8012A0E4(0, 0);
            GAME_WORDS->value1B20 = 0.0f;
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 10:
        e->valueA4 += step;
        if (e->valueA4 >= 60.0f) {
            fn_800F93A4(player, 0, 0, 1, 120);
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 11:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-97.0f, fn_800EAC80(65.0f, 255.0f, e->valueA4, 120.0f), 557.0f,
                    fn_800EAC80(0.12f, -0.13f, e->valueA4, 120.0f), 3.7f, 470.0f);
        e->valueA4 += step;
        if (e->valueA4 >= 120.0f) {
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 12:
        e->valueA4 += step;
        if (e->valueA4 >= 140.0f) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(122.0f, 83.0f, 5230.0f, 0.19f, 3.87f, 280.0f);
            fn_800F93A4(player, 0x74, 0, 1, 120);
            player->transform.position.x = 62.26f;
            player->transform.position.y = 0.0f;
            player->transform.position.z = 407.55f;
            player->transform.rotation.y = 0.17f;
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 13:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(122.0f, 83.0f, fn_800EAC80(5230.0f, 403.0f, e->valueA4, 340.0f), 0.19f,
                    fn_800EAC80(3.87f, 5.5547781f, e->valueA4, 340.0f), 280.0f);
        e->valueA4 += step;
        if (e->valueA4 >= 340.0f) {
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    case 14:
        e->valueA4 += step;
        if (e->valueA4 >= 100.0f) {
            e->state = 0x64;
        }
        break;
    case 0x64:
        fn_8012A548(0, 0);
        e->state++;
        break;
    case 0x65:
        if (fn_8012A584(0, 0) != 0 && fn_8012A4B0() != 0 && fn_8018AF60(e, 8) == 0) {
            fn_8010F614(player, 0, 0, 0);
            GAME_WORDS->flagsA74 &= ~0x20000000;
            fn_8019C7CC(e->objD8);
            fn_8019C7CC(e->objDC);
            fn_8019C7CC(e->objE0);
            fn_8012A4FC(0, 0);
            player->transform.rotation.x = 0.0f;
            player->value78 = 1.0f;
            player->value7C = 1.0f;
            player->scale80 = 1.0f;
            fn_8018AB50(player, 0.0f, 3500.0f, 0.0f, 1);
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        return;
    }
    if (e->state <= 5) {
        GAME_WORDS->value1B20 += 0.00174532935f;
    }
    if (e->state >= 6 && e->state <= 9) {
        GAME_WORDS->value1B20 -= 0.00174532935f;
    }
    if (e->objDC != NULL) {
        e->objDC->transform.rotation.y += 0.0174532924f;
    }
}

void fn_80177620(StageCtl *e) {
    GameEntity *first;
    GameEntity *second;
    Prop7C8 *prop;
    s16 i;

    first = (GameEntity *)fn_800F47C8(-1, 7, 0x82, 0, 0xFF, 0.0f, 0.0f, 200.0f, 6050.0f, 0x202, 0);
    e->objE4 = first;
    second = (GameEntity *)fn_800F47C8(-1, 7, 0x83, 0, 0xFF, 0.0f, 0.0f, -50.0f, 0.0f, 0x202, 0);
    e->objE8 = second;
    e->objEC = (GameEntity *)fn_800F47C8(-1, 7, 0x84, 0, 0xFF, 0.0f, 0.0f, 100.0f, 6050.0f, 0x202, 0);
    if (second != NULL) {
        fn_800EA618((u8 *)second + 0x250, first, 0);
    }
    prop = fn_8011C894(0x69);
    prop->flags8C &= ~4;
    prop = fn_8011C894(0x6A);
    prop->flags8C &= ~4;
    prop = fn_8011C894(0x3F);
    prop->flags8C |= 4;
    prop = fn_8011C894(0x41);
    prop->flags8C |= 4;
    if (GAME_WORDS->flags144 & 0x80000000) {
        prop = fn_8011C894(0x69);
        prop->flags8C |= 4;
        prop = fn_8011C894(0x6A);
        prop->flags8C |= 4;
        prop = fn_8011C894(0x3F);
        prop->flags8C &= ~4;
        prop = fn_8011C894(0x41);
        prop->flags8C &= ~4;
        fn_8019CF9C(e);
        return;
    }
    e->objD8 = fn_8009F3C4(-1, 0x6B707, 0x74, 0, 0xFF, 0.0f, 0.0f, 0.0f, 5400.0f, 0x202, 0xFF, 0);
    if (e->objD8 != NULL) {
        S16AT(e->objD8, 0xA2) = 3;
    }
    e->objDC = fn_8009F3C4(-1, 0x6B707, 0x74, 0, 0xFF, 0.0f, 0.0f, 0.0f, 7400.0f, 0x202, 0xFF, 0);
    if (e->objDC != NULL) {
        S16AT(e->objDC, 0xA2) = 4;
    }
    e->objE0 = fn_8009F3C4(-1, 0x6B707, 0x74, 0, 0xFF, 0.0f, 0.0f, 0.0f, 8500.0f, 0x202, 0xFF, 0);
    if (e->objE0 != NULL) {
        S16AT(e->objE0, 0xA2) = 5;
    }
    for (prop = *(Prop7C8 **)((u8 *)lbl_803381B0 + 0xC);
         prop < *(Prop7C8 **)((u8 *)lbl_803381B0 + 0xC) + U32AT(lbl_803381B0, 0x40); prop++) {
        if (prop->kind7B8 == 0x26) {
            e->props[0] = prop;
            prop->flags8C &= ~4;
        }
        if (prop->kind7B8 == 0x27) {
            e->props[1] = prop;
            prop->flags8C &= ~4;
        }
        if (prop->kind7B8 == 0x28) {
            e->props[2] = prop;
            prop->flags8C &= ~4;
        }
        if (prop->kind7B8 == 0x29) {
            e->props[3] = prop;
            prop->flags8C &= ~4;
        }
    }
    for (i = 0; i < 9; i++) {
        fn_800F47C8(-1, 7, 0x85, i, 0xFF, 0.0f, 0.0f, -30.0f, i * 500.0f + 1110.0f, 0x202, 0);
        fn_800F47C8(-1, 7, 0x86, i, 0xFF, 0.0f, 0.0f, -30.0f, i * 500.0f + 1190.0f, 0x202, 0);
    }
    fn_800FE8C0(e, 1, 0);
}

void fn_80177A84(StageCtl *e) {
    f32 step = lbl_803381B0->value52484;
    ActorA88 *actor;

    switch (e->sub) {
    case 0:
        e->sub++;
        break;
    case 1:
        if (lbl_803381B0->flagsAB0 & 0x40000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x85, 4, 6);
            fn_8009FEC0(0x86, 4, 6);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-19.0f, 160.0f, 1215.0f, -0.24f, 3.53f, 960.0f);
            fn_80129D10(1, 10);
            e->valueA4 = 0.0f;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 2:
        for (actor = *(ActorA88 **)((u8 *)lbl_803381B0 + 8);
             actor < *(ActorA88 **)((u8 *)lbl_803381B0 + 8) + U32AT(lbl_803381B0, 0x3C); actor++) {
            if ((actor->flags8C & 3) == 3) {
                if (actor->state94 == 0x85 && actor->state95 == e->timer) {
                    actor->position.z -= 20.0f;
                }
                if (actor->state94 == 0x86 && actor->state95 == e->timer) {
                    actor->position.z += 20.0f;
                }
            }
        }
        e->valueA4 += step;
        if (e->valueA4 >= 6.0f) {
            e->valueA4 = 0.0f;
            e->timer++;
            if (e->timer > 9) {
                e->sub++;
            }
        }
        break;
    case 3:
        e->valueA4 += step;
        if (e->valueA4 >= 15.0f) {
            for (actor = *(ActorA88 **)((u8 *)lbl_803381B0 + 8);
                 actor < *(ActorA88 **)((u8 *)lbl_803381B0 + 8) + U32AT(lbl_803381B0, 0x3C); actor++) {
                if ((actor->flags8C & 3) == 3) {
                    if (actor->state94 == 0x85) {
                        fn_8019C7CC(actor);
                    }
                    if (actor->state94 == 0x86) {
                        fn_8019C7CC(actor);
                    }
                }
            }
            lbl_803381B0->flagsC5C |= 0x80000000;
            fn_8018A744(e, 0);
            fn_800FE8C0(e, 2, 0);
        }
        break;
    }
}

void fn_80177D90(StageCtl *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    s32 z;

    switch (e->sub) {
    case 0:
        e->sub++;
        e->valueA4 = 0.0f;
        break;
    case 1:
        if (lbl_803381B0->flagsA70 & 0x8000000) {
            break;
        }
        if ((lbl_803381B0->flagsA90 & 0x12000000) == 0x10000000) {
            lbl_803381B0->flagsA90 |= 0x2000000;
            fn_800FE8C0(e, 3, 0);
            break;
        }
        if ((lbl_803381B0->flagsA90 & 0x9000000) == 0x8000000) {
            lbl_803381B0->flagsA90 |= 0x1000000;
            fn_800FE8C0(e, 4, 0);
            break;
        }
        if ((lbl_803381B0->flagsA90 & 0x4800000) == 0x4000000) {
            lbl_803381B0->flagsA90 |= 0x800000;
            fn_800FE8C0(e, 5, 0);
            break;
        }
        e->valueA4 += step;
        if (e->valueA4 >= 0.0f && !(lbl_803381B0->flagsA90 & 0x80000000)) {
            lbl_803381B0->flagsA90 |= 0x80000000;
            z = player->position184.z;
            if (z <= 4150.0f) {
                z = 4150;
            }
            if (z >= 8150.0f) {
                z = 8150;
            }
            z = z - 4150.0f;
            z += 499;
            z /= 500;
            z *= 500;
            z = z + 4150.0f;
            if (S8AT(lbl_803381B0, 0xF1) <= 1) {
                fn_8009F3C4(-1, 0x6B707, 0x61, 1, 0xFF, 3.14159274f, 0.0f, -200.0f, z, 1, 0xFF, 0);
            }
        }
        if (e->valueA4 >= 40.0f && !(lbl_803381B0->flagsA90 & 0x40000000)) {
            lbl_803381B0->flagsA90 |= 0x40000000;
            fn_8009F3C4(-1, 0x6B707, 0x61, 0, 0xFF, 3.14159274f, 1200.0f, 600.0f, 8600.0f, 1, 0xFF, 0);
        }
        if (e->valueA4 >= 100.0f && !(lbl_803381B0->flagsA90 & 0x20000000)) {
            lbl_803381B0->flagsA90 |= 0x20000000;
            fn_8009F3C4(-1, 0x6B707, 0x61, 0, 0xFF, 3.14159274f, 1200.0f, 900.0f, 8600.0f, 1, 0xFF, 0);
        }
        if (e->valueA4 >= 360.0f) {
            lbl_803381B0->flagsA90 &= ~0xE0000000;
            e->valueA4 = 0.0f;
        }
        if ((GAME_WORDS->flags138 & 0x80000000) && (lbl_803381B0->flagsAB0 & 0x80000000)) {
            fn_800FE8C0(e, 7, 0);
        }
        break;
    }
}

void fn_8017816C(StageCtl *e) {
    GameEntity *obj = e->objD8;
    f32 step = lbl_803381B0->value52484;
    Prop7C8 *prop;

    switch (e->sub) {
    case 0:
        fn_8018A344(3, 3);
        fn_8009FEC0(0x82, 4, 6);
        fn_8009FEC0(0x83, 4, 6);
        fn_8009FEC0(0x84, 4, 6);
        fn_8009FEC0(0x74, 3, 6);
        fn_8009FEC0(0xDB, 4, 6);
        fn_8009FEC0(0x1A, 4, 6);
        lbl_803381B0->flagsA80 |= 0xC0000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(90.0f, 180.0f, 5845.0f, 0.04f, 4.08f, 470.0f);
        fn_80129E1C(obj, 11, 5);
        e->valueA4 = 0.0f;
        e->sub++;
        break;
    case 1:
        prop = e->props[0];
        if (e->state == 4) {
            prop = e->props[1];
        }
        if (e->state == 5) {
            prop = e->props[2];
        }
        e->valueA4 += step;
        if ((s32)e->valueA4 % 10 <= 4) {
            prop->flags8C |= 4;
        } else {
            prop->flags8C &= ~4;
        }
        if (e->valueA4 > 60.0f) {
            prop->flags8C |= 4;
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 2:
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            if ((lbl_803381B0->flagsA90 & 0x3800000) == 0x3800000) {
                fn_800FE8C0(e, 6, 0);
            } else {
                fn_8018A744(e, 0);
                fn_800FE8C0(e, 2, 0);
            }
        }
        break;
    }
}

void fn_801783D0(StageCtl *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *first = e->objE4;
    GameEntity *second = e->objE8;
    GameEntity *third = e->objEC;
    Prop7C8 *prop;

    switch (e->sub) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(90.0f, 180.0f, 5845.0f, 0.04f, 4.08f, 470.0f);
        prop = e->props[3];
        prop->flags8C |= 4;
        fn_80129D10(0, 0x5E);
        e->valueA4 = 0.0f;
        e->sub++;
        break;
    case 1:
        prop = e->props[3];
        e->valueA4 += step;
        if ((s32)e->valueA4 % 10 <= 4) {
            prop->flags8C |= 4;
        } else {
            prop->flags8C &= ~4;
        }
        if (e->valueA4 > 60.0f) {
            prop->flags8C |= 4;
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 2:
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(-14.0f, 190.0f, 6005.0f, 0.29f, 3.7f, 570.0f);
            fn_80129D10(1, 0);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 3:
        second->transform.rotation.z += step * 0.174532935f;
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 4:
        e->valueA4 += step;
        if (e->valueA4 > 10.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 5:
        first->transform.position.y += step * 5.0f;
        third->transform.position.y -= step * 5.0f;
        if (first->transform.position.y >= 400.0f) {
            fn_80005378(2, 10, 10.0f);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 6:
        e->valueA4 += step;
        if (e->valueA4 > 60.0f) {
            ((FlagWord *)U32AT(first, 0x304))->flags &= ~0x4000000;
            GAME_WORDS->flags138 |= 0x80000000;
            fn_8018A744(e, 0);
            fn_800D75D4(13);
            fn_800FE8C0(e, 2, 0);
        }
        break;
    }
}

void fn_801786F4(StageCtl *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *first = e->objE4;
    GameEntity *second = e->objE8;
    GameEntity *third = e->objEC;
    Prop7C8 *prop;
    s16 i;

    switch (e->sub) {
    case 0:
        if (lbl_803381B0->flagsAB0 & 0x80000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            fn_8009FEC0(0x74, 3, 6);
            fn_8009FEC0(0xDB, 4, 6);
            fn_8009FEC0(0x1A, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(11.0f, 190.0f, 6106.0f, -0.03f, 5.55f, 670.0f);
            prop = fn_8011C894(0x69);
            prop->flags8C |= 4;
            prop = fn_8011C894(0x6A);
            prop->flags8C |= 4;
            prop = fn_8011C894(0x3F);
            prop->flags8C &= ~4;
            prop = fn_8011C894(0x41);
            prop->flags8C &= ~4;
            fn_80129D10(1, 2);
            fn_8018B180(0x100, 1);
            for (i = 0; i < 1; i++) {
                GAME_WORDS->flags148[i] = GAME_WORDS->wordsAF0[i];
            }
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 1:
        first->transform.position.y -= step * 5.0f;
        third->transform.position.y += step * 5.0f;
        if (first->transform.position.y <= 200.0f) {
            first->transform.position.y = 200.0f;
            third->transform.position.y = 100.0f;
            fn_80005378(2, 10, 10.0f);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 2:
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 3:
        second->transform.rotation.z -= step * 0.174532935f;
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 4:
        e->valueA4 += step;
        if (e->valueA4 > 10.0f) {
            ((FlagWord *)U32AT(first, 0x304))->flags |= 0x4000000;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_80178A0C(StageCtl *e) {
    lbl_802466D4[e->state](e);
}

void fn_80178A44(StageCtl *e) {
    GameEntity *first;
    GameEntity *second;

    switch (e->sub) {
    case 0:
        first = (GameEntity *)fn_800F47C8(-1, 7, 0x82, 0, 0xFF, 0.0f, 0.0f, 200.0f, 12150.0f, 0x202, 0);
        e->objD8 = first;
        second = (GameEntity *)fn_800F47C8(-1, 7, 0x83, 0, 0xFF, 0.0f, 0.0f, -50.0f, 0.0f, 0x202, 0);
        e->objDC = second;
        e->objE0 = (GameEntity *)fn_800F47C8(-1, 7, 0x84, 0, 0xFF, 0.0f, 0.0f, 100.0f, 12150.0f, 0x202, 0);
        if (second != NULL) {
            fn_800EA618((u8 *)second + 0x250, first, 0);
        }
        if (GAME_WORDS->flags144 & 0x40000000) {
            fn_8019CF9C(e);
            break;
        }
        e->slots118[0] = (GameEntity *)fn_800F47C8(-1, 0x47, 0x8B, 0, 0xFF, 0.0f, 0.0f, 460.0f, 6850.0f, 0x202, 0);
        e->slots118[1] = (GameEntity *)fn_800F47C8(-1, 0x47, 0x8C, 0, 0xFF, 0.0f, 0.0f, 460.0f, 6850.0f, 0x202, 0);
        e->slots118[2] = (GameEntity *)fn_800F47C8(-1, 0x47, 0x8B, 0, 0xFF, 0.0f, 0.0f, 460.0f, 8350.0f, 0x202, 0);
        e->slots118[3] = (GameEntity *)fn_800F47C8(-1, 0x47, 0x8C, 0, 0xFF, 0.0f, 0.0f, 460.0f, 8350.0f, 0x202, 0);
        e->slots118[4] = (GameEntity *)fn_800F47C8(-1, 0x47, 0x8B, 0, 0xFF, 0.0f, 0.0f, 460.0f, 9850.0f, 0x202, 0);
        e->slots118[5] = (GameEntity *)fn_800F47C8(-1, 0x47, 0x8C, 0, 0xFF, 0.0f, 0.0f, 460.0f, 9850.0f, 0x202, 0);
        e->slots118[6] = (GameEntity *)fn_800F47C8(-1, 0x47, 0x8B, 0, 0xFF, 0.0f, 0.0f, 460.0f, 11350.0f, 0x202, 0);
        e->slots118[7] = (GameEntity *)fn_800F47C8(-1, 0x47, 0x8C, 0, 0xFF, 0.0f, 0.0f, 460.0f, 11350.0f, 0x202, 0);
        e->sub++;
        break;
    case 1:
        if (lbl_803381B0->flagsAB0 & 0x10000000) {
            fn_8009F3C4(-1, 0x6B707, 0xD1, 0, 0xFF, 3.14159274f, 0.0f, 0.0f, 10350.0f, 0x300201, 0xFF, 0);
            fn_8009F3C4(-1, 0x6B707, 0xD1, 0, 0xFF, 3.14159274f, 0.0f, 0.0f, 14350.0f, 0x300201, 0xFF, 0);
            lbl_803381B0->flagsC5C |= 0x40000000;
            e->sub = 0;
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    }
}

void fn_80178DF8(StageCtl *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *first = e->objD8;
    GameEntity *second = e->objDC;
    GameEntity *third = e->objE0;

    switch (e->sub) {
    case 0:
        if ((lbl_803381B0->flagsA70 & 0x400) && (GAME_WORDS->flags144 & 0x40000000)) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-83.0f, 160.0f, 11952.0f, 0.15f, 3.77f, 450.0f);
            fn_80129D10(1, 0);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 1:
        second->transform.rotation.z += step * 0.174532935f;
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 2:
        e->valueA4 += step;
        if (e->valueA4 > 10.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 3:
        first->transform.position.y += step * 5.0f;
        third->transform.position.y -= step * 5.0f;
        if (first->transform.position.y >= 400.0f) {
            fn_80005378(2, 10, 10.0f);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 4:
        e->valueA4 += step;
        if (e->valueA4 > 60.0f) {
            ((FlagWord *)U32AT(first, 0x304))->flags &= ~0x4000000;
            fn_8018A744(e, 0);
            e->valueA4 = 0.0f;
            fn_800FE8C0(e, 2, 0);
        }
        break;
    }
}

void fn_80179054(StageCtl *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *first = e->objD8;
    GameEntity *second = e->objDC;
    GameEntity *third = e->objE0;
    s16 i;

    switch (e->sub) {
    case 0:
        if (lbl_803381B0->flagsAB0 & 0x8000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(11.0f, 190.0f, 12191.0f, -0.03f, 5.55f, 670.0f);
            fn_80129D10(1, 2);
            fn_8018B180(0x200, 1);
            for (i = 0; i < 1; i++) {
                GAME_WORDS->flags148[i] = GAME_WORDS->wordsAF0[i];
            }
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 1:
        first->transform.position.y -= step * 5.0f;
        third->transform.position.y += step * 5.0f;
        if (first->transform.position.y <= 200.0f) {
            first->transform.position.y = 200.0f;
            third->transform.position.y = 100.0f;
            fn_80005378(2, 10, 10.0f);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 2:
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 3:
        second->transform.rotation.z -= step * 0.174532935f;
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 4:
        e->valueA4 += step;
        if (e->valueA4 > 10.0f) {
            ((FlagWord *)U32AT(first, 0x304))->flags |= 0x4000000;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_801792DC(StageCtl *e) {
    GameEntity *obj;

    lbl_802466F4[e->state](e);
    obj = e->slots118[0];
    if (obj != NULL) {
        obj->transform.rotation.z += 0.00174532935f;
        if (obj->transform.rotation.z >= 6.28318548f) {
            obj->transform.rotation.z -= 6.28318548f;
        }
    }
    obj = e->slots118[1];
    if (obj != NULL) {
        obj->transform.rotation.z += 0.00174532935f;
        if (obj->transform.rotation.z >= 6.28318548f) {
            obj->transform.rotation.z -= 6.28318548f;
        }
    }
    obj = e->slots118[4];
    if (obj != NULL) {
        obj->transform.rotation.z += 0.00174532935f;
        if (obj->transform.rotation.z >= 6.28318548f) {
            obj->transform.rotation.z -= 6.28318548f;
        }
    }
    obj = e->slots118[5];
    if (obj != NULL) {
        obj->transform.rotation.z += 0.00174532935f;
        if (obj->transform.rotation.z >= 6.28318548f) {
            obj->transform.rotation.z -= 6.28318548f;
        }
    }
    obj = e->slots118[2];
    if (obj != NULL) {
        obj->transform.rotation.z -= 0.00174532935f;
        if (obj->transform.rotation.z <= 0.0f) {
            obj->transform.rotation.z += 6.28318548f;
        }
    }
    obj = e->slots118[3];
    if (obj != NULL) {
        obj->transform.rotation.z -= 0.00174532935f;
        if (obj->transform.rotation.z <= 0.0f) {
            obj->transform.rotation.z += 6.28318548f;
        }
    }
    obj = e->slots118[6];
    if (obj != NULL) {
        obj->transform.rotation.z -= 0.00174532935f;
        if (obj->transform.rotation.z <= 0.0f) {
            obj->transform.rotation.z += 6.28318548f;
        }
    }
    obj = e->slots118[7];
    if (obj != NULL) {
        obj->transform.rotation.z -= 0.00174532935f;
        if (obj->transform.rotation.z <= 0.0f) {
            obj->transform.rotation.z += 6.28318548f;
        }
    }
}

void fn_80179520(StageCtl *e) {
    GameEntity *first;
    GameEntity *second;

    switch (e->sub) {
    case 0:
        if (GAME_WORDS->flags144 & 0x20000000) {
            fn_8019CF9C(e);
            break;
        }
        first = (GameEntity *)fn_800F47C8(-1, 7, 0x82, 0, 0xFF, 0.0f, 0.0f, 200.0f, 15245.0f, 0x202, 0);
        e->objD8 = first;
        second = (GameEntity *)fn_800F47C8(-1, 7, 0x83, 0, 0xFF, 0.0f, 0.0f, -50.0f, 0.0f, 0x202, 0);
        e->objDC = second;
        e->objE0 = (GameEntity *)fn_800F47C8(-1, 7, 0x84, 0, 0xFF, 0.0f, 0.0f, 100.0f, 15245.0f, 0x202, 0);
        if (second != NULL) {
            fn_800EA618((u8 *)second + 0x250, first, 0);
        }
        e->sub++;
        break;
    case 1:
        if (lbl_803381B0->flagsAB0 & 0x4000000) {
            lbl_803381B0->flagsC5C |= 0x20000000;
            e->sub = 0;
            e->valueA4 = 0.0f;
            e->state++;
        }
        break;
    }
}

void fn_80179698(StageCtl *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *first = e->objD8;
    GameEntity *second = e->objDC;
    GameEntity *third = e->objE0;

    switch (e->sub) {
    case 0:
        if ((lbl_803381B0->flagsA70 & 0x400) && (GAME_WORDS->flags144 & 0x20000000)) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-2.0f, 160.0f, 15188.0f, 0.18f, 3.74f, 520.0f);
            fn_80129D10(1, 0);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 1:
        second->transform.rotation.z += step * 0.174532935f;
        e->valueA4 += step;
        if (e->valueA4 > 30.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 2:
        e->valueA4 += step;
        if (e->valueA4 > 10.0f) {
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 3:
        first->transform.position.y += step * 5.0f;
        third->transform.position.y -= step * 5.0f;
        if (first->transform.position.y >= 400.0f) {
            fn_80005378(2, 10, 10.0f);
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 4:
        e->valueA4 += step;
        if (e->valueA4 > 60.0f) {
            ((FlagWord *)U32AT(first, 0x304))->flags &= ~0x4000000;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_801798E0(StageCtl *e) {
    lbl_80246700[e->state](e);
}

void fn_80179918(StageCtl *e) {
    fn_8018A220(6, 3, 0, 0.0f, 0.0f, 0.0f);
}

void fn_80179954(StageCtl *e) {
    fn_8018D1FC(e, 18, lbl_80247FD4, lbl_80247F44, 0);
}

void fn_8017998C(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_802480B4, lbl_802480AC, 1);
}
