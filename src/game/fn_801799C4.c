#include "game.h"

/*
 * Stage scripts from 0x801799C4 to 0x8017B1BC: one source file (its float
 * pools run back to back from 0x8020C0C0, and a padding word ends it before
 * the next file's 8-aligned pool at 0x8020C1B8).
 */

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))

/* One 0x7C8-byte entry of the array at Game+0xC (count at Game+0x40). */
typedef struct Prop7C8 {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0xA4 - 0x90];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x178 - 0xAC];
    u32 flags178;
    u8 pad17C[0x27C - 0x17C];
    f32 matrix27C[3][4];
    u8 pad2AC[0x7B8 - 0x2AC];
    u16 kind7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Prop7C8;

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub;
    u8 sub92;
    u8 pad93[0x9C - 0x93];
    s16 timer;
    u8 pad9E[0xD8 - 0x9E];
    GameEntity *objD8;
    GameEntity *objDC;
    GameEntity *objE0;
    GameEntity *objE4;
    GameEntity *objE8;
    GameEntity *objEC;
    GameEntity *objF0;
} StageCtl;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x4];
    u8 *actors4;    /* 0x1270-byte entries, count at 0x38 */
    u8 *actors8;    /* 0xA88-byte entries, count at 0x3C */
    Prop7C8 *props; /* count at 0x40 */
    u8 pad10[0x38 - 0x10];
    u32 count38;
    u32 count3C;
    u32 count40;
    u8 pad44[0x13C - 0x44];
    u32 flags13C;
    u8 pad140[0x15D - 0x140];
    u8 value15D;
    u8 pad15E[0x160 - 0x15E];
    u8 value160;
    u8 pad161[0xA9C - 0x161];
    u32 flagsA9C;
    u8 padAA0[0x52432 - 0xAA0];
    u8 value52432;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* The entity's flag words from 0x17C on, as a bit array (bit 0 is the top bit). */
typedef struct {
    u8 pad0[0x17C];
    u32 bits17C[2];
} EntityBits;
#define BIT_CLEAR(o, n) (((EntityBits *)(o))->bits17C[(n) >> 5] &= ~(0x80000000 >> ((n) & 0x1F)))
#define BIT_SET(o, n) (((EntityBits *)(o))->bits17C[(n) >> 5] |= 0x80000000 >> ((n) & 0x1F))

typedef struct {
    u32 flags;
    f32 x;
    f32 y;
} Overlay8248;
extern Overlay8248 *lbl_80338248;

extern GameEntity lbl_802C6280;
extern u8 lbl_802480C0[];
extern u8 lbl_802480C8[];
extern u8 lbl_802480D4[];
extern u8 lbl_802480DC[];
extern u8 lbl_802480E8[];
extern u8 lbl_802480F0[];
extern u8 lbl_802480FC[];
extern u8 lbl_80248104[];

f32 sqrtf(f32);
void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
void fn_8000365C(s32);
s32 fn_8009F7C4(s32);
GameEntity *fn_8009F844(s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009FEC0(s16, s16, s32);
s32 fn_800A42C4(GameEntity *, s32, s32, s32, s32);
s32 fn_800C3358(GameWorldObject *, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
void fn_800E0E2C(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void *fn_800E6EAC(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, GameEntity *owner);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
void fn_800EA618(void *, GameEntity *, int);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
GameEntity *fn_800F49B4(s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_8011825C(s32);
void *fn_8011C894(s32);
void fn_8012A0E4(s32 index, s32 id);
void fn_8012A1C0(s32 index);
s32 fn_8012A200(int a);
void fn_8012A368(s32);
void fn_8018A220(s32, s32, s32, f32, f32, f32);
void fn_8018A344(s32, s32);
void fn_8018A6A0(void *, s32, f32, f32, f32, f32, f32);
void fn_8018A744(void *e, int a);
void fn_8018AB50(void *o, f32 x, f32 y, f32 z, int a);
s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
void fn_8018B3E4(s32, s32, s32, s32);
void fn_8018D1FC(void *, s32, void *, void *, s32);
s32 fn_80190A04(void *, s32, s32, s32, s32);
u32 fn_80192A6C(void);
void fn_8019C444(void *o);
s32 fn_8019C7CC(void *o);
s32 fn_8019CF9C(void *e);
u32 fn_8019D630(void);
#define VOICE(n) fn_8000365C(fn_8011825C(n))

void fn_80179D1C(GameEntity *actor, u16 *kinds, s32 count, s32 mode, f32 delta);
void fn_80179E30(u16 *kinds, s32 count, f32 delta, s32 mode);

void fn_801799C4(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;
    Prop7C8 *prop = NULL;
    f32 delta = 0.0f;
    u16 kindsA[5] = {6, 7, 0xDD, 0x6E, 0x7E};
    u16 kindsC[1] = {0x96};
    u16 kindsB[10] = {0x342, 0x5C, 0x5D, 0x5E, 0x5F, 0x5F, 0x60, 0x61, 0x74, 0x3B};
    GameEntity *obj;
    f32 angle;
    s16 i;

    switch (e->state) {
    case 0:
        lbl_803381B0->flagsA78 |= 0x20000;
        e->state++;
        break;
    case 1:
        if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
            delta = player->position184.z - F32AT(player, 0x1BC);
            angle = delta * 6.2831855f / 5497.787f;
            F32AT(player, 0x2958) = F32AT(player, 0x2954);
            F32AT(player, 0x2954) += delta;
            obj = fn_800F49B4(0x7C);
            obj->flags8C |= 0x40;
            obj->transform.rotation.x -= angle;
            for (i = 0; i < GAME_WORDS->count38; i++) {
                fn_80179D1C((GameEntity *)(GAME_WORDS->actors4 + i * 0x1270), kindsA, 5, 3, delta);
            }
            for (i = 0; i < GAME_WORDS->count3C; i++) {
                fn_80179D1C((GameEntity *)(GAME_WORDS->actors8 + i * 0xA88), kindsC, 1, 4, delta);
            }
            fn_80179E30(kindsB, 10, delta, 7);
            player->position184.z = 3000.0f;
            player->transform.position.z = 0.0f;
            F32AT(player, 0x1F8) = 3000.0f;
            player->vector19C.z = 0.0f;
        }
        for (prop = GAME_WORDS->props; prop < GAME_WORDS->props + GAME_WORDS->count40; prop++) {
            switch (prop->kind7B8) {
            case 3:
            case 0x103:
                prop->flags178 |= 0x10;
                prop->valueA4 -= delta * 0.001f + 0.0005f;
                if (prop->valueA4 > 1.0f) {
                    prop->valueA4 = 0.0f;
                }
                PSMTXTrans(prop->matrix27C, prop->valueA4, 0.0f, 1.0f);
                break;
            case 4:
            case 0x104:
                prop->flags178 |= 0x10;
                prop->valueA8 -= delta * 0.001f + 0.001f;
                if (prop->valueA8 > 1.0f) {
                    prop->valueA8 = 0.0f;
                }
                PSMTXTrans(prop->matrix27C, prop->valueA8, 0.0f, 1.0f);
                break;
            }
        }
        prop = fn_8011C894(0x101);
        if (GAME_WORDS->flagsA9C & 0x1C00000) {
            prop->flags8C &= ~4;
        } else {
            prop->flags8C |= 4;
        }
        break;
    }
}

void fn_80179D1C(GameEntity *actor, u16 *kinds, s32 count, s32 mode, f32 delta) {
    GameEntity *player = &lbl_802C6280;
    s16 i;

    if (actor->flags8C & 1) {
        for (i = 0; i < count; i++) {
            if (actor->state94 == kinds[i]) {
                if (mode == 3) {
                    if (sqrtf(fn_800E90A4(&player->position184, &actor->position184)) < 500.0f) {
                        actor->position184.z -= delta;
                        return;
                    }
                    if ((player->position184.z < actor->position184.z && delta > 0.0f) ||
                        (player->position184.z > actor->position184.z && delta < 0.0f)) {
                        actor->position184.z -= delta;
                        return;
                    }
                } else {
                    actor->position184.z -= delta;
                }
            }
        }
    }
}

void fn_80179E30(u16 *kinds, s32 count, f32 delta, s32 mode) {
    u32 *active = (u32 *)((u8 *)lbl_803381B0 + 0x4C2E0);
    GameWorldObject *obj;
    s16 i;
    s16 j;

    for (i = 0; i < lbl_803381B0->worldObjectCount; i++) {
        if ((active[i >> 5] >> (i & 0x1F)) & 1) {
            obj = &lbl_803381B0->worldObjects[i];
            for (j = 0; j < count; j++) {
                if (fn_800C3358(obj, kinds[j])) {
                    F32AT(obj, 0x48) -= delta;
                }
            }
        }
    }
}

void fn_80179F04(void) {
    fn_8018A220(6, 2, 0, 0.0f, 0.0f, 0.0f);
}

void fn_80179F40(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_802480C8, lbl_802480C0, 0);
}

void fn_80179F78(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_802480DC, lbl_802480D4, 1);
}

void fn_80179FB0(StageCtl *e) {
    GameVec3 pos;
    GameEntity *player = &lbl_802C6280;
    GameRecord2C *record = lbl_803381B0->records18;
    u32 bits[4] = {0xD, 0xE, 0x10, 0xF};
    GameEntity *objD8 = e->objD8;
    GameEntity *objDC = e->objDC;
    GameEntity *objE0 = e->objE0;
    GameEntity *objE4 = e->objE4;
    GameEntity *objE8 = e->objE8;
    GameEntity *objEC = e->objEC;
    GameEntity *objF0 = e->objF0;
    GameWorldObject *spark;

    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0:
        objD8 = fn_8009F3C4(-1, 0x6B707, 7, 0, 0xFF, 0.0f, 0.0f, 0.0f, 3200.0f, 0x300201, 0xFF, 0);
        e->objD8 = objD8;
        objDC = (GameEntity *)fn_800F47C8(-1, 7, 8, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
        e->objDC = objDC;
        objE0 = (GameEntity *)fn_800F47C8(-1, 0x47, 0x7C, 0, 0xFF, 0.0f, 0.0f, -2460.0f, 0.0f, 0x202, 0);
        e->objE0 = objE0;
        objE4 = fn_8009F3C4(-1, 0x707, 0x7C, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->objE4 = objE4;
        switch (fn_80192A6C()) {
        case 0:
            e->objE8 = fn_800E6EAC(-1, 7, 0xA, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, objDC);
            break;
        case 2:
            e->objE8 = fn_800E6EAC(-1, 7, 0xB, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, objDC);
            break;
        case 1:
            e->objE8 = fn_800E6EAC(-1, 7, 0xC, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, objDC);
            break;
        case 3:
            objEC = (GameEntity *)fn_800F47C8(-1, 7, 0x49, 0, 0xFF, 0.0f, 0.0f, 30.0f, 0.0f, 0x202, 0);
            e->objEC = objEC;
            if (objEC != NULL) {
                fn_800EA618(&objEC->unk250, objDC, 0);
            }
            objF0 = (GameEntity *)fn_800F47C8(-1, 7, 0x4A, 0, 0xFF, 0.0f, 0.0f, 30.0f, 0.0f, 0x202, 0);
            e->objF0 = objF0;
            if (objF0 != NULL) {
                fn_800EA618(&objF0->unk250, objDC, 0);
            }
            break;
        }
        if (GAME_WORDS->flags13C & 0x40000000) {
            fn_800E28FC(0x14000000, 0xFF, 0, 20, 0);
            e->state = 0x6E;
            break;
        }
        GAME_WORDS->flags13C |= 0x40000000;
        fn_8018A344(1, 3);
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(7, 3, 6);
        fn_8009FEC0(0x7C, 3, 6);
        fn_8009FEC0(8, 4, 6);
        fn_8009FEC0(0x7C, 4, 6);
        fn_8009FEC0(0x49, 4, 6);
        fn_8009FEC0(0x4A, 4, 6);
        fn_8009FEC0(0xA, 2, 6);
        lbl_803381B0->flagsA70 = (lbl_803381B0->flagsA70 | 0x2000) & ~8;
        fn_8018A6A0(player, 1, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f);
        player->flags8C &= ~4;
        GAME_WORDS->value52432 = 0;
        player->flags17C &= ~0x1000000;
        player->flags17C |= 0x800000;
        player->flags17C &= ~0x600000;
        player->flags17C |= 0x100000;
        player->flags17C &= ~0xF8000;
        BIT_CLEAR(player, bits[fn_80192A6C()]);
        player->flags17C &= ~0x10000000;
        fn_8018A6A0(objE4, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        objE4->flags8C &= ~4;
        fn_800EA618(&objE4->unk250, player, 4);
        fn_8018A6A0(objD8, 1, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f);
        objD8->flags17C &= ~0x2000000;
        objD8->flags17C |= 0x1000000;
        objD8->flags17C &= ~0x800000;
        objD8->flags17C &= ~0x100000;
        objD8->flags17C |= 0x80000;
        objD8->flags17C &= ~0x40000;
        objD8->flags8C &= ~4;
        fn_8018A6A0(objDC, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f);
        objDC->referenceY = -30000.0f;
        objDC->flags8C &= ~4;
        objE0->scale80 = 1.0f;
        objE0->value7C = 1.0f;
        objE0->value78 = 1.0f;
        record->value18 = -1.57f;
        fn_8012A368(2);
        e->timer = 0;
        e->state++;
        break;
    case 1:
        fn_800F93A4(objD8, 0xCE, 0, 0x1000, 0);
        VOICE(8);
        objD8->flags8C |= 4;
        e->timer = 0;
        e->state++;
        break;
    case 2:
        if (e->timer++ > 0x177) {
            fn_800F93A4(objD8, 0xCF, 0, 0x1000, 0);
            VOICE(0xA);
            fn_800F93A4(player, 0xD4, 0, 0x1080, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 3:
        e->timer++;
        if (e->timer == 0xB4) {
            pos = objDC->transform.position;
            spark = fn_800C513C(0x22C, 0, (GameVec3 *)(player->value84 + 0xA0));
            if (spark != NULL) {
                fn_800C52FC(spark, 0x8000, 0xF0, 0x10, 0, 0.96f, 10.0f, 0.0f, 0.0f);
            }
        }
        if (e->timer > 0xC7) {
            fn_800F93A4(player, 0xD4, 0, 0x1000, 0);
            fn_800F93A4(objDC, 0xD8, 0, 0x1000, 0);
            player->flags8C |= 4;
            objDC->flags8C |= 4;
            objE4->flags8C |= 4;
            record->value18 = -0.31f;
            fn_800A42C4(objD8, 0x80000002, 0, 1, 0);
            objD8->flagsD8 |= 0x100;
            objD8->transform.rotation.y = 3.14159274f;
            player->alpha277 = 0;
            player->flags8C |= 0x10;
            objDC->alpha277 = 0;
            objDC->flags8C |= 0x10;
            e->timer = 0;
            e->state++;
        }
        break;
    case 4:
        if (player->alpha277 <= 0xE0) {
            player->alpha277 += 0x10;
        } else {
            player->alpha277 = 0xFF;
            player->flags8C &= ~0x10;
        }
        if (objDC->alpha277 <= 0xE0) {
            objDC->alpha277 += 0x10;
        } else {
            objDC->alpha277 = 0xFF;
            objDC->flags8C &= ~0x10;
        }
        if (e->timer == 0x10E) {
            {
                Overlay8248 *overlay = lbl_80338248;
                Game *game = lbl_803381B0;

                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
                game->flagsA98 |= 0x500;
            }
        }
        if (e->timer++ > 0x151) {
            fn_800F93A4(player, 0xD5, 0, 0x1000, 0);
            fn_800F93A4(objDC, 0xD9, 0, 0x1000, 0);
            VOICE(0xC);
            lbl_803381B0->flagsA98 &= ~0x400;
            lbl_803381B0->flagsA98 &= ~0x100;
            e->timer = 0;
            e->state++;
        }
        break;
    case 5:
        if (e->timer++ > 0xB3) {
            fn_800F93A4(objDC, 0xDA, 0, 0x1000, 0);
            VOICE(0xE);
            e->timer = 0;
            e->state++;
        }
        break;
    case 6:
        if (e->timer++ > 0x95) {
            fn_800F93A4(player, 0xD6, 0, 0x1000, 0);
            fn_800F93A4(objDC, 0xDB, 0, 0x1000, 0);
            VOICE(0x10);
            e->timer = 0;
            e->state++;
        }
        break;
    case 7:
        if (e->timer++ > 0x5B) {
            fn_800F93A4(player, 0xD7, 0, 0x1000, 0);
            fn_800F93A4(objDC, 0xDC, 0, 0x1000, 0);
            fn_800F93A4(objE4, 0xDD, 0, 0x1000, 0);
            objDC->value78 = 0.25f;
            objDC->value7C = 0.25f;
            objDC->scale80 = 0.25f;
            VOICE(0x12);
            e->timer = 0;
            e->state++;
        }
        break;
    case 8:
        if (e->timer++ > 0x63) {
            player->flags17C |= 0x10000000;
            BIT_SET(player, bits[fn_80192A6C()]);
            objDC->flags8C &= ~4;
            {
                Overlay8248 *overlay = lbl_80338248;
                Game *game = lbl_803381B0;

                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
                game->flagsA98 |= 0x100;
            }
            e->timer = 0;
            e->state++;
        }
        break;
    case 9:
        if (e->timer++ > 0x31) {
            lbl_803381B0->flagsA98 &= ~0x100;
            fn_800F93A4(player, 0x2E, 0, 0, 10);
            F32AT(player, 0x104) = 0.5f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 10:
        if (e->timer == 0x78) {
            lbl_803381B0->flagsA98 |= 0x100000;
            {
                Overlay8248 *overlay = lbl_80338248;
                Game *game = lbl_803381B0;

                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
                game->flagsA98 |= 0x500;
            }
            fn_8018B3E4(0x487, 0x78, 0, 0x10);
        }
        if (e->timer++ > 0xEF) {
            fn_800F93A4(player, 0xDE, 0, 0x1000, 0);
            F32AT(player, 0x104) = 1.0f;
            VOICE(0x14);
            lbl_803381B0->flagsA98 &= ~0x100500;
            objD8->transform.position.x = 0.0f;
            objD8->transform.position.y = -29.0f;
            objD8->transform.position.z = 443.0f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 11:
        if (e->timer++ > 0x12B) {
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
        e->state = 0x6E;
    case 0x6E:
        fn_8019C7CC(objDC);
        player->alpha277 = 0xFF;
        player->flags8C &= ~0x10;
        player->scale80 = 1.0f;
        player->value7C = 1.0f;
        player->value78 = 1.0f;
        objD8->scale80 = 1.2f;
        objD8->value7C = 1.2f;
        objD8->value78 = 1.2f;
        objE0->scale80 = 0.35f;
        objE0->value7C = 0.35f;
        objE0->value78 = 0.35f;
        objE0->transform.position.x = 7600.0f;
        objE0->transform.position.y = -870.0f;
        objE0->transform.position.z = 0.0f;
        fn_8012A0E4(0, 2);
        switch (fn_80192A6C()) {
        case 0:
        case 1:
        case 2:
            fn_8019C444(objE8);
            break;
        case 3:
            fn_8019C7CC(objEC);
            fn_8019C7CC(objF0);
            break;
        }
        player->flags17C &= ~0xC00000;
        player->flags17C |= 0x1200000;
        player->flags17C &= ~0x180000;
        fn_8019C7CC(objDC);
        objE4->flags7A8 |= 0x80000000;
        player->flags17C |= 0x10000000;
        BIT_SET(player, bits[fn_80192A6C()]);
        if (!(lbl_803381B0->flagsA70 & 0x8000)) {
            fn_8018AB50(player, 0.0f, 3000.0f, 0.0f, 1);
            fn_8018AB50(objD8, 0.0f, 3200.0f, 3.14159274f, 1);
        }
        lbl_803381B0->flagsC5C |= 0x80000000;
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

void fn_8017AE54(StageCtl *e) {
    GameEntity *obj;

    switch (e->state) {
    case 0:
        if (fn_8009F7C4(7) != 0) {
            obj = fn_8009F844(0xCF);
            if (obj != NULL) {
                obj->flags7A8 |= 0x80000000;
            }
            e->sub = 0;
            e->sub92 = 0;
            e->state++;
            GAME_WORDS->value15D = GAME_WORDS->value160;
        }
        break;
    case 1:
        if (fn_80190A04(e, 6, 5, 7, 4) != 0) {
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
            fn_800E0E2C();
            fn_8018A220(6, 5, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_8017AF3C(StageCtl *e) {
    GameVec3 start = {7580.0f, 400.0f, 800.0f};
    GameVec3 step = {0.0f, 0.0f, -800.0f};
    u8 variant = fn_8019D630() % 3;
    GameEntity *obj;

    switch (e->sub) {
    case 0:
        e->sub++;
        break;
    case 1:
        if (lbl_803381B0->flagsA70 & 0x8000000) {
            break;
        }
        if (!(lbl_803381B0->flagsA90 & 0x80000000)) {
            break;
        }
        if (fn_8009F844(0xCF) != NULL) {
            break;
        }
        obj = fn_8009F3C4(-1, 0x6B707, 0xCF, variant, 4, 0.0f, 2400.0f, -1000.0f, 2800.0f, 0x202, 0xFF, 0);
        if (obj != NULL) {
            obj->timer9D8 = 500.0f;
            *(GameVec3 *)&obj->value7AC = start;
            *(GameVec3 *)&obj->value7C4 = step;
            if (obj->state95 == 2) {
                obj->angle7B0 = 270.0f;
                obj->value7C4 = 1.0f;
                obj->value7C8 = 10.0f;
            }
            lbl_803381B0->flagsA90 &= ~0x80000000;
        }
        break;
    }
}

void fn_8017B0F8(StageCtl *e) {
    GameEntity *obj;

    if (e->state == 0) {
        obj = fn_8011C894(0x30);
        obj->flags8C &= ~4;
        e->state++;
    }
}

void fn_8017B14C(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_802480F0, lbl_802480E8, 0);
}

void fn_8017B184(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_80248104, lbl_802480FC, 1);
}
