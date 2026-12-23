/* A stage's script controller. fn_8014E988 runs one of the handlers of lbl_80240B5C: fn_8014E9E8
   (kind 0) spawns the stage object, fn_8014EDB4 (kind 1) runs the camera moves, cues and fades keyed
   on the controller's state and timer, and fn_8014EBE0 (kind 2) places the player and the stage
   object once the music stream has ended. They share the pool 0x80208B30..0x80208D20. */
#include "game.h"

#define PI 3.14159274f

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 pad94[0xA2 - 0x94];
    s16 timerA2;
    u8 padA4[0xD8 - 0xA4];
    GameEntity *objD8;
    GameEntity *objDC;
} Ctl;

/* The first GameRecord2C (game.h) Game+0x18 points at; only value18 is used here. */
typedef struct {
    u8 pad0[4];
    GameVec3 position;
    u8 pad10[8];
    f32 value18;
} CamTarget;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* The primitives at Game+0x4E120: only the flag word is used here. */
typedef struct {
    u8 pad0[0x10];
    u32 flags10;
} Quad;

/* The words of Game this file uses by offset; game.h names only the one at 0x18, as records18. */
typedef struct {
    u8 pad0[0x18];
    CamTarget *camera18;
    u8 pad1C[0x11C - 0x1C];
    u32 flags11C;
    u8 pad120[0x1AF4 - 0x120];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
    u8 pad1B28[0xDF20 - 0x1B28];
    Marker markerDF20;
    u8 padDF30[0x4E120 - 0xDF30];
    Quad *quad4E120;
    Quad *quads4E124[21];
    u8 pad4E178[0x52488 - 0x4E178];
    void *obj52488;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* The player's objects that go with targetFA8 (game_entity.h has a float at 0x1038). */
typedef struct {
    u8 pad0[0x1038];
    GameWorldObject *object1038;
    GameWorldObject *object103C;
} PlayerObjects;
#define PLAYER_OBJECTS(p) ((PlayerObjects *)(p))

extern GameEntity lbl_802C6280;
extern void (*lbl_80240B5C[])(Ctl *);
extern u8 lbl_80240B68[];

void *memset();
s32 fn_8018AC50(void *e, GameVec3 *a, GameVec3 *b);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void fn_801920D0(s32, void *, s32);
s32 fn_8011825C(s32);
void fn_800D8464(GameEntity *, s32);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_8018B3E4(s32, s32, s32, s32);
void fn_8019CAC0(void *);
void fn_8014FF04(void *);
void fn_800FE8C0(void *, s32, s32);
GameEntity *fn_800F47C8(int a, int b, int c, int d, f32 x, f32 y, int e, f32 z, f32 w, int f, u8 group);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void *fn_800F49B4(s32);
void fn_8019C7CC(void *);
void fn_800A3118(GameEntity *);
void fn_8018B500(s32, s32, s32);
void fn_8018A744(void *, s32);
void fn_8018B180(s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8019CF9C(void *);
void fn_80120964(void);
void fn_8018A344(s32, s32);
s32 fn_8012A0C4(u16, s32);
s32 fn_80129E1C(GameEntity *, s32, s32);

/* Runs the handler for the controller's kind; once flags11C has 0x8000 it only sets the player's z
   and calls fn_8019CF9C. */
void fn_8014E988(Ctl *e) {
    if (GAME_WORDS->flags11C & 0x8000) {
        lbl_802C6280.position184.z = 3000.0f;
        fn_8019CF9C(e);
        return;
    }
    lbl_80240B5C[e->kind90](e);
}

/* Kind 0: spawns the stage object and drops the player's target with its two objects. Then it keeps
   the object in kind 6 until flagsAB0 has 0x20000000, and moves the controller on to kind 1. */
void fn_8014E9E8(Ctl *e) {
    GameEntity *p = &lbl_802C6280;
    GameEntity *a = NULL;
    s16 i;

    switch (e->state91) {
    case 0:
        a = fn_8009F3C4(-1, 0x6B707, 1, 0, -1.5707964f, 0xFF, 0.0f, 9200.0f, 3800.0f, 0x300201, 0xFF, 0);
        if (a != NULL) {
            fn_800FE8C0(a, 6, 0);
            a->position184.x = 490.0f;
            a->position184.z = 3475.0f;
            a->flags7A8 &= ~1;
            GAME_WORDS->quad4E120->flags10 &= ~4;
            for (i = 0; i < 21; i++) {
                GAME_WORDS->quads4E124[i]->flags10 &= ~4;
            }
            if (PLAYER_OBJECTS(p)->object1038 != NULL) {
                fn_8019CAC0(PLAYER_OBJECTS(p)->object1038);
            }
            PLAYER_OBJECTS(p)->object1038 = NULL;
            if (PLAYER_OBJECTS(p)->object103C != NULL) {
                fn_8019CAC0(PLAYER_OBJECTS(p)->object103C);
            }
            PLAYER_OBJECTS(p)->object103C = NULL;
            p->targetFA8 = NULL;
            e->objD8 = a;
            e->state91++;
        }
        break;
    case 1:
        if (lbl_803381B0->flagsAB0 & 0x20000000) {
            fn_80120964();
            fn_8018A344(1, 0);
            fn_8018B180(1, 1);
            e->kind90 = 1;
            e->state91 = 0;
        } else {
            a = e->objD8;
            if (a->kind90 != 6) {
                fn_800FE8C0(a, 6, 0);
            }
            if (fn_8012A0C4((s8)a->pad795, 0x17) == 0) {
                fn_80129E1C(a, 0x17, 0);
                fn_800E348C(a, 0x14, 0, 0, 10);
            }
        }
        break;
    }
}

/* Kind 2: stops the music stream (fn_8012A1C0), waits until it has ended (fn_8012A200), then places the
   player and the stage object and spawns entity 0x10160007. */
void fn_8014EBE0(Ctl *e) {
    GameVec3 pos = {0.0f, 9200.0f, 3130.0f};
    GameEntity *a = e->objD8;
    GameEntity *p = &lbl_802C6280;
    void *o;

    switch (e->state91) {
    case 0:
        fn_8012A1C0(0);
        e->state91++;
    case 1:
        if (fn_8012A200(0) != 0) {
            p->angle2EC = 0.0f;
            p->angle194 = 0.0f;
            p->position184 = pos;
            lbl_803381B0->flagsA98 &= ~0x80000000;
            a->position184.y = 9200.0f;
            a->position184.z = 3845.0f;
            a->position184.x = 0.0f;
            a->flags7A8 |= 1;
            p->flags17C &= ~0x00C00000;
            p->flags17C |= 0x01200000;
            p->flags17C &= ~0x00180000;
            fn_8009F3C4(-1, 0x10160007, 0x56, 4, 0.0f, 0xFF, 0.0f, 10060.0f, 2475.0f, 0x202, 0xFF, 0);
            o = fn_800F49B4(0x77);
            if (o != NULL) {
                fn_8019C7CC(o);
            }
            p->targetFA8 = a;
            fn_800A3118(a);
            fn_800FE8C0(a, 1, 1);
            fn_8018B500(0x57, 3, 1);
            fn_8018A744(e, 1);
            fn_8018B180(0x100, 1);
            fn_8019C7CC(e->objDC);
            GAME_WORDS->flags11C |= 0x8000;
            fn_8012A0E4(0, 3);
            fn_8019CF9C(e);
        }
        break;
    }
}

/* The stage's scripted sequence: the camera moves, the player's and the object's cues and
   the fades, keyed on the controller's state and timer. */
void fn_8014EDB4(Ctl *e) {
    CamTarget *cam = GAME_WORDS->camera18;
    GameVec3 pos = {0.0f, 9200.0f, 3130.0f};
    GameEntity *p = &lbl_802C6280;
    GameEntity *a = e->objD8;
    GameVec3 rot = {0.0f, 0.0f, 0.0f};
    Marker *marker = &GAME_WORDS->markerDF20;
    GameVec3 pos2 = {256.0f, 224.0f, 0.0f};
    GameEntity *b = e->objDC;

    if (fn_8018AC50(e, &pos, &rot) != 0) {
        e->state91 = 0x1C;
    }
    switch (e->state91) {
    case 0:
        if (p->referenceY <= p->position184.y) {
            fn_800F93A4(p, 5, 0, 0, 10);
        } else {
            fn_800F93A4(p, 0x82, 0, 1, 15);
        }
        e->state91++;
        fn_8012A478();
        break;
    case 1:
        p->value7EC += 0.8f;
        p->referenceY = 9200.0f;
        if (p->referenceY >= p->position184.y) {
            if (fn_8012A4B0() != 0) {
                fn_8012A368(0x15);
                fn_801920D0(0x13, lbl_80240B68, 0);
                fn_800D8464(p, fn_8011825C(8));
                fn_800F93A4(p, 0x82, 0, 1, 5);
                p->flags17C &= ~0x01000000;
                p->flags17C |= 0x00800000;
                p->flags17C &= ~0x00600000;
                p->flags17C |= 0x00100000;
                p->flags17C &= ~0x00080000;
                p->flags7A8 &= ~0x40;
                e->state91++;
            }
        }
        break;
    case 2:
        fn_8012A1C0(0);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1276.0f, 9310.0f, 1385.0f, 0.22f, 4.71f, 260.0f);
        fn_800E348C(a, 0x15, 0, 0, 0);
        fn_800F93A4(p, 0x82, 0, 1, 0);
        e->state91++;
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        p->angle194 += fn_800E9358(&p->position184, &a->position184, p->angle194, 0.10471976f);
        fn_80004FF8(1263.0f, 9330.0f, 1441.0f, 0.18f, 5.17f, 260.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 4.0f;
        lbl_803381B0->value1C00 = 4.0f;
        if (a->flags174 & 0x10000) {
            e->timerA2 = 0x90;
            e->state91++;
        }
        break;
    case 4:
        if (e->timerA2 == 0x90) {
            fn_800E348C(a, 0x13, 0, 0, 0);
        }
        if (--e->timerA2 < 0) {
            e->timerA2 = 0x1E9;
            e->state91++;
        }
        break;
    case 5:
        if (e->timerA2 == 0x15E) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1534.0f, 9420.0f, 1540.0f, 0.15f, 4.93f, 260.0f);
            cam->value18 = -0.0f;
        }
        if (e->timerA2 == 0x8C) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(1534.0f, 9420.0f, 1540.0f, 0.15f, 4.93f, 165.0f);
            lbl_803381B0->flagsA78 |= 0x08000000;
            lbl_803381B0->flagsA98 |= 0x100;
            lbl_803381B0->value1BFC = 0.2f;
            lbl_803381B0->value1C00 = 0.2f;
            marker->flags |= 1;
            marker->position = pos2;
            fn_80005378(2, 10, 20.0f);
        }
        if (e->timerA2 == 0x55) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(1534.0f, 9420.0f, 1540.0f, 0.15f, 4.93f, 70.0f);
            lbl_803381B0->flagsA78 |= 0x08000000;
            lbl_803381B0->value1BFC = 0.2f;
            lbl_803381B0->value1C00 = 0.2f;
            fn_80005378(2, 10, 20.0f);
        }
        if (--e->timerA2 < 0) {
            lbl_803381B0->flagsA98 &= ~0x100;
            e->state91++;
        }
        break;
    case 6:
        p->angle2EC = 0.62f;
        p->angle194 = 0.62f;
        p->position184.z = 3290.0f;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(1279.52f, 9250.0f, 1369.9f, 0.43f, 0.32f, 61.0f);
        cam->value18 = 0.3f;
        fn_800F93A4(p, 0x83, 0, 0, 5);
        b = fn_800F47C8(-1, 0x307, 0x8D, 1, 0.0f, -15.0f, 0xFF, 1.0f, 1.0f, 0x202, 0);
        if (b != NULL) {
            b->value78 = b->value7C = b->scale80 = 1.2f;
            b->transform.rotation.x = -0.5f;
            b->transform.rotation.y = 0.21f;
            b->transform.rotation.z = 0.23f;
            b->flags8C |= 0x10;
            b->alpha277 = 1;
            b->timerB0 = 4.2333331f;
            e->objDC = b;
        }
        e->timerA2 = 0x181;
        e->state91++;
        break;
    case 7:
        if (--e->timerA2 < 0) {
            e->state91++;
        }
        break;
    case 8:
        fn_800F93A4(p, 0x82, 0, 1, 10);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(1534.0f, 9420.0f, 1540.0f, 0.15f, 4.93f, 260.0f);
        cam->value18 = 0.0f;
        e->timerA2 = 0xAC;
        e->state91++;
        break;
    case 9:
        if (e->timerA2 == 0xA4) {
            fn_800E348C(a, 0x18, 0, 0, 10);
        }
        if (--e->timerA2 > 0xA1) {
            break;
        }
        if (a->flags174 & 0x10000) {
            fn_800E348C(a, 3, 0, 0, 6);
            a->value7EC = 15.0f;
            fn_80005378(2, 10, 20.0f);
            e->state91++;
        }
        break;
    case 10:
        if (a->value7EC < 0.0f) {
            fn_800E348C(a, 4, 0, 0, 6);
            e->state91++;
        }
    case 11:
        a->position184.x -= 4.0f;
        a->position184.z += 3.0f;
        a->angle194 = -0.7853982f;
        a->value7EC += 1.6f;
        GAME_WORDS->cameraPos1B00.x -= 3.5f;
        GAME_WORDS->cameraPos1B00.y -= 1.0f;
        GAME_WORDS->cameraPos1B00.z += 1.8f;
        GAME_WORDS->cameraTarget1AF4.x = a->transform.position.x;
        GAME_WORDS->cameraTarget1AF4.z = a->transform.position.z;
        if (a->transform.position.y + 100.0f > GAME_WORDS->cameraTarget1AF4.y) {
            e->state93 = 1;
        }
        if (e->state93 != 0) {
            GAME_WORDS->cameraTarget1AF4.y = a->transform.position.y + 100.0f;
        }
        if (a->position184.x < 0.0f) {
            a->flags7A8 |= 1;
        }
        if (a->position184.y <= a->referenceY) {
            fn_8014FF04(e);
            a->position184.y = a->referenceY;
            fn_80005378(2, 0x14, 20.0f);
            fn_800E348C(a, 5, 0, 1, 6);
            a->position184.x = 0.0f;
            a->flags7A8 |= 1;
            e->timerA2 = 10;
            e->state91++;
        }
        break;
    case 12:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1244.0f, 9330.0f, 1872.0f, 0.32f, 4.82f, 340.0f);
        e->state91++;
        fn_8018B3E4(0x481, 0xC8, 0, 0);
        break;
    case 13:
        if (--e->timerA2 < 0) {
            fn_800E348C(a, 0x16, 0, 0, 6);
            e->timerA2 = 0x7D;
            e->state91++;
        }
        break;
    case 14:
        if (e->timerA2 == 0x3C) {
            fn_80005378(2, 4, 20.0f);
        }
        if (--e->timerA2 < 0) {
            fn_8019CAC0(GAME_WORDS->obj52488);
            e->state91++;
        }
        break;
    case 15:
        a->flags8C |= 0x00800000;
        a->angle194 = PI;
        p->angle194 = 0.0f;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(1101.0f, 9390.0f, 1334.0f, -0.2f, 4.09f, 410.0f);
        cam->value18 = -1.42f;
        e->state91++;
        break;
    case 16:
        e->timerA2 = 0x1DD;
        fn_800E348C(a, 0x19, 0, 0, 6);
        a->flags8C &= ~0x00800000;
        e->state91++;
        break;
    case 17:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1199.0f, 9270.0f, 1371.0f, 0.25f, 3.67f, 200.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 4.5f;
        lbl_803381B0->value1C00 = 4.5f;
        if (--e->timerA2 < 0) {
            fn_800E348C(a, 0x17, 0, 1, 0x32);
            e->state91++;
        }
        break;
    case 18:
        fn_800F93A4(p, 0x84, 0, 0, 0xC);
        e->timerA2 = 0x1E;
        e->state91++;
        break;
    case 19:
        if (--e->timerA2 < 0) {
            e->state91++;
        }
        break;
    case 20:
        e->timerA2 = 0x384;
        fn_800E348C(a, 0x1A, 0, 0, 0xF);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1195.0f, 9270.0f, 1631.0f, 0.36f, 9.98f, 141.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 2.0f;
        lbl_803381B0->value1C00 = 2.0f;
        e->state91++;
        break;
    case 21:
        if (p->flags174 & 0x10000) {
            fn_800F93A4(p, 0x82, 0, 1, 0xC);
        }
        if (e->timerA2 == 0x157) {
            fn_80004FF8(1312.0f, 9320.0f, 1869.0f, 0.18f, 3.46f, 380.0f);
            lbl_803381B0->flagsA78 |= 0x08000000;
            lbl_803381B0->value1BFC = 4.0f;
            lbl_803381B0->value1C00 = 4.0f;
        }
        e->timerA2--;
        if (a->flags174 & 0x10000) {
            fn_800E348C(a, 0x17, 0, 1, 0xC);
            e->state91++;
        }
        break;
    case 22:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(1200.0f, 9260.0f, 1350.0f, 0.32f, 4.86f, 100.0f);
        fn_800F93A4(p, 0x85, 0, 0, 0);
        cam->value18 = 0.8f;
        e->timerA2 = 0x272;
        e->state91++;
        break;
    case 23:
        if (b != NULL && b->state92 == 0) {
            if ((f32)(s32)b->alpha277 < 254.0f - b->timerB0) {
                b->alpha277 = (f32)(s32)b->alpha277 + b->timerB0;
            }
            b->timerAC += 1.0f;
            if (b->timerAC >= 60.0f) {
                b->state92++;
            }
        }
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1219.0f, 9260.0f, 1338.0f, 0.29f, 5.73f, 120.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 8.0f;
        lbl_803381B0->value1C00 = 8.0f;
        if (--e->timerA2 < 0) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(1261.0f, 9320.0f, 1940.0f, 0.11f, 3.11f, 600.0f);
            e->timerA2 = 10;
            lbl_803381B0->flagsA98 |= 0x80;
            lbl_803381B0->flagsA98 |= 0x80000000;
            e->state91++;
        }
        break;
    case 24:
        if (--e->timerA2 < 0) {
            lbl_803381B0->flagsA98 &= ~0x80;
            lbl_803381B0->flagsA98 &= ~0x80000000;
            e->state91++;
        }
        break;
    case 25:
        fn_800F93A4(p, 0x82, 0, 1, 0);
        cam->value18 = 2.17f;
        fn_800E348C(a, 0x1B, 0, 0, 5);
        e->timerA2 = 0x244;
        e->state91++;
        break;
    case 26:
        if (e->timerA2 == 0x1FB) {
            lbl_803381B0->flagsA98 |= 0x100;
            marker->flags |= 1;
            marker->position = pos2;
            fn_80005378(2, 10, 20.0f);
            GAME_WORDS->value1B24 -= 125.0f;
            fn_800050EC(0, 0, 1);
        }
        if (e->timerA2 == 0x1B2) {
            fn_80005378(2, 10, 20.0f);
            fn_80004FF8(1289.0f, 9280.0f, 1717.0f, 0.25f, 2.9f, 180.0f);
        }
        e->timerA2--;
        if (a->flags174 & 0x10000) {
            lbl_803381B0->flagsA98 &= ~0x100;
            marker->flags &= ~1;
            e->timerA2 = 0;
            e->state91++;
        }
        break;
    case 27:
        if (++e->timerA2 > 20) {
            e->state91 = 0x1C;
        }
        break;
    case 28:
        fn_800FE8C0(e, 2, 0);
        break;
    }
}
