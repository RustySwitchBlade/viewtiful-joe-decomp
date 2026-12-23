/* A stage's scripted ending: the player's fall onto the stage, the cheering crowd, the
   conveyor object, the portrait effects and the fades, keyed on the controller's state and
   timers, and the three objects it spawns while the ending runs. */
#include "game.h"

#define PI 3.14159274f

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x92];
    u8 state92;
    u8 sub93;
    u8 pad94[0x9C - 0x94];
    s16 timer9C;
    s16 timer9E;
    u8 padA0[4];
    f32 valueA4;
    u8 padA8[0xB0 - 0xA8];
    f32 angleB0;
    u8 padB4[0xD8 - 0xB4];
    struct Actor *objD8;
    struct Actor *objDC;
    struct Actor *objE0;
    struct Actor *objE4;
    struct Actor *objE8;
    struct Actor *objEC;
    u8 padF0[0x198 - 0xF0];
    s32 value198;
    u8 pad19C[4];
    s16 value1A0;
} Ctl;

/* The entity fields this file touches, by offset (the player and the stage's objects). */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    f32 value78;
    f32 value7C;
    f32 scale80;
    u32 value84;
    u8 pad88[4];
    u32 flags8C;
    u8 pad90[0x174 - 0x90];
    u32 flags174;
    u32 flags178;
    u32 flags17C;
    u8 pad180[4];
    GameVec3 position184;
    f32 value190;
    f32 angle194;
    f32 value198;
    GameVec3 vector19C;
    u8 pad1A8[0x250 - 0x1A8];
    u32 unk250;
    u8 pad254[0x277 - 0x254];
    u8 alpha277;
    u8 pad278[0x2C4 - 0x278];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x794 - 0x2D8];
    s8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    GameVec3 velocity7AC;
    u8 pad7B8[0x7E8 - 0x7B8];
    s32 value7E8;
    f32 value7EC;
} Actor;

/* A spawned effect (fn_800C503C) and its link block at 0x114. */
typedef struct {
    u8 pad0[0x34];
    u16 count34;
    u16 value36;
    u16 value38;
    Actor *target3C;
    u32 value40;
} EffectLink;
typedef struct {
    u8 pad0[0x88];
    f32 value88;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    f32 value9C;
    u8 padA0[0xCA - 0xA0];
    u8 valueCA;
    u8 padCB[0x10C - 0xCB];
    u32 value10C;
    u8 pad110[4];
    EffectLink link114;
} Effect;

/* A sprite (fn_800C5228) and a world object (fn_800C513C). */
typedef struct {
    u8 pad0[0x5C];
    f32 value5C;
    u8 pad60[0x98 - 0x60];
    f32 value98;
    f32 value9C;
} Piece;

/* The camera target block Game+0x18 points at. */
typedef struct {
    u8 pad0[4];
    GameVec3 position;
} CamTarget;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x18];
    CamTarget *camera18;
    u8 pad1C[0xE0 - 0x1C];
    u16 valueE0;
    u8 padE2[0x1AF4 - 0xE2];
    GameVec3 cameraTarget1AF4;
    u8 pad1B00[0x1B10 - 0x1B00];
    f32 value1B10;
    u8 pad1B14[0x1B24 - 0x1B14];
    f32 value1B24;
    u8 pad1B28[0x1DFC - 0x1B28];
    f32 matrix1DFC[3][4];
    u8 pad1E2C[0xDFF0 - 0x1E2C];
    u8 flagDFF0;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

#define PLAYER ((Actor *)&lbl_802C6280)
extern u8 lbl_8023C074[];

void PSMTXIdentity(void *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
s32 fn_800FE1AC(Actor *, s32);
void fn_8012BFA0(Ctl *);
void fn_8012C1F8(Actor *);
void fn_80003480(void);
s32 fn_8018AC50(void *e, GameVec3 *a, GameVec3 *b);
void fn_800E2A84(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8018A344(s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
Actor *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_8018A6A0(void *, s32, f32, f32, f32, f32, f32);
void fn_800EA618(void *, Actor *, int);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
s32 fn_800D7A54(void *);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void fn_801920D0(s32, void *, s32);
Piece *fn_800C5228(s32, s32, GameVec3 *, s32);
s32 fn_8011825C(s32);
void fn_800D8464(Actor *, s32);
void fn_800E0744(s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, s32, GameVec3 *, s32, s32);
f32 fn_8019D704(void);
f32 fn_8019D6A4(void);
Piece *fn_800C513C(s32, s32, GameVec3 *);
s32 fn_80005378(s32, s32, f32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
Actor *fn_800F47C8(int a, int b, int c, int d, f32 x, int e, f32 y, f32 z, f32 w, int f, u8 group);
Effect *fn_800C503C(s32, s32, u32, s32);
void fn_8018A220(s32, s32, s32, f32, f32, f32);



/* A stage's scripted ending: the player's fall, the cheering crowd, the conveyor, the
   portraits and the fades, keyed on the controller's state and timers. */
void fn_8012AF20(Ctl *e) {
    CamTarget *cam = GAME_WORDS->camera18;
    GameVec3 pos;
    s32 voices[4] = {0x39, 0x73, 0x74, 0x75};
    Actor *p = PLAYER;
    Actor *c = e->objE4;
    Actor *a = e->objE8;
    Actor *b;
    Piece *o;
    Effect *fx;
    EffectLink *link;
    s16 i;
    s32 state;

    GAME_WORDS->valueE0 = 0;
    fn_800FE1AC(p, 0);
    fn_8012BFA0(e);
    if (fn_8018AC50(e, NULL, NULL) != 0) {
        e->state92 = 0x1B;
        lbl_803381B0->flagsA80 |= 0x000F8000;
    }
    state = e->state92;
    switch (state) {
    case 0:
        p->flags8C |= 0x00040006;
        p->flags7A8 |= 0x20;
        p->position184.x = 0.0f;
        p->position184.y = 10000.0f;
        p->position184.z = 15000.0f;
        p->value78 = p->value7C = p->scale80 = 1.0f;
        fn_800E2A84();
        PSMTXIdentity(GAME_WORDS->matrix1DFC);
        e->value198 = fn_800E28FC(0x14000000, -1, 0, 0x14, 0);
        fn_8018A344(1, 0);
        GAME_WORDS->valueE0 = state;
        fn_800FE1AC(p, 0);
        lbl_803381B0->flagsA80 |= 0x000F8000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 700.0f, 12000.0f, 0.15f, 4.71f, 550.0f);
        GAME_WORDS->cameraTarget1AF4.y = 10000.0f;
        lbl_803381B0->flagsA98 &= ~0x8000;
        p->angle194 = -PI / 2;
        a = fn_8009F3C4(-1, 0x40707, 0x85, 0, 0.0f, 0xFF, -530.0f, 545.0f, 14355.0f, 0x202, 0xFF, 0);
        e->objE8 = a;
        b = fn_8009F3C4(-1, 0x707, 0x7C, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->objEC = b;
        if (a != NULL) {
            a->velocity7AC.x = 0.0f;
            a->value190 = PI / 2;
            a->velocity7AC.y = 5.0f;
            a->velocity7AC.z = 7.0f;
            a->flags17C &= ~0x00C00000;
            a->flags17C |= 0x01200000;
            a->flags17C &= ~0x10000000;
            a->flags17C &= ~0x00DF8000;
            fn_8018A6A0(b, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            fn_800EA618(&b->unk250, a, 4);
            b->flags178 |= 0x000A0000;
        }
        fn_800F93A4(p, 0x3B, 0, 1, 0);
        e->state92++;
        break;
    case 1:
        if (fn_800D7A54(e) != 0) {
            e->sub93 = 0;
            e->state92++;
        }
        break;
    case 2:
        switch (e->sub93) {
        case 0:
            fn_8012A478();
            e->sub93++;
        case 1:
            if (fn_8012A4B0() != 0) {
                fn_8012A368(4);
                fn_801920D0(0xE, lbl_8023C074, 0);
                lbl_803381B0->flagsA98 |= 0x8000;
                e->timer9C = 0;
                e->sub93++;
            }
            break;
        case 2:
            cam->position.y = 0.0f;
            PSVECAdd(&a->position184, &a->velocity7AC, &a->position184);
            if (++e->timer9C > 0x50) {
                e->sub93 = 5;
            }
            break;
        case 5:
            PSVECAdd(&a->position184, &a->velocity7AC, &a->position184);
            pos.x = 256.0f;
            pos.y = 224.0f;
            o = fn_800C5228(0x22C, 1, &pos, 0x11);
            if (o != NULL) {
                o->value9C = 0.1f;
                o->value98 = 0.1f;
            }
            fn_800050EC(0, 0, 1);
            e->timer9C = 0;
            e->state92++;
            break;
        }
        break;
    case 3:
        PSVECAdd(&a->position184, &a->velocity7AC, &a->position184);
        if (++e->timer9C > 0x78) {
            p->flags7A8 &= ~0x20;
            fn_800D8464(PLAYER, fn_8011825C(0x3C));
            e->state92++;
        }
        break;
    case 4:
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 0.5f;
        lbl_803381B0->value1C00 = 0.5f;
        GAME_WORDS->cameraTarget1AF4.y = (p->vector19C.y + 200.0f) - 200.0f;
        p->position184.y -= 8.0f;
        if (p->position.y < 500.0f) {
            fn_800E0744(0);
            GAME_WORDS->cameraTarget1AF4.y = (p->vector19C.y + 200.0f) - 200.0f;
            e->state92++;
        }
        break;
    case 5:
        p->position184.y -= 0.5f;
        if (p->value7E8 == 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 170.0f, 12000.0f, 0.18f, 4.71f, 550.0f);
        }
        if (p->position184.y <= p->referenceY) {
            for (i = 0; i <= 3; i++) {
                fn_800067D0(p->group794, p->flags8C & 0x80000, &p->position, &p->rotation, 0, &pos, 0, 0);
                pos.x += fn_8019D704() * 20.0f;
                pos.z += fn_8019D704() * 20.0f;
                pos.y += fn_8019D6A4() * 10.0f;
                o = fn_800C513C(0x128, 1, &pos);
                if (o != NULL) {
                    o->value98 = 0.8f;
                    o->value5C = 1.0f;
                }
            }
            fn_80005378(2, 0xF, 20.0f);
            p->angle194 = 0.0f;
            fn_800F93A4(p, 0x38, 0, 0, 0);
            e->timer9C = 0;
            e->state92++;
        }
        break;
    case 6:
        if (++e->timer9C > 0x78) {
            e->state92++;
            e->timer9C = 0;
            e->timer9E = 0;
            e->sub93 = 0;
        }
        break;
    case 7:
        if (p->flags174 & 0x10000) {
            fn_800F93A4(p, voices[e->timer9C], 0, 1, 4);
            if ((u16)++e->timer9C > 3) {
                e->state92++;
            }
        }
    case 8:
        if (e->timer9C > 2) {
            switch (e->sub93) {
            case 0:
                e->sub93++;
            case 1:
                fn_800D8464(PLAYER, fn_8011825C(0x3E));
                e->sub93++;
            case 2:
                if (++e->timer9E > 0x208) {
                    e->value1A0 = 1;
                    e->state92++;
                    e->timer9C = 0;
                    e->timer9E = 0;
                }
                break;
            }
        }
        break;
    case 9:
        p->flags2C4 |= 0x00040000;
        e->value198 = fn_800E28FC(0x4000000, 0, 0xFF, 0x3C, 0);
        lbl_803381B0->flagsA70 |= 0x20;
        lbl_803381B0->flagsA8C |= 0x0A000000;
        fn_800F93A4(p, 0x76, 0, 1, 4);
        e->state92++;
    case 10:
        if (p->flags174 & 0x10000) {
            fn_800F93A4(p, 0x77, 0, 1, 4);
            e->state92++;
        }
    case 11:
        if (fn_800E2A20(e->value198) != 0) {
            p->flags2C4 &= ~0x00040000;
            fn_800E2A5C(e->value198);
            lbl_803381B0->flagsA80 |= 0x8000;
            lbl_803381B0->flagsA70 &= ~0x20;
            e->state92++;
        }
    case 12:
        if (++e->timer9C > 0x370) {
            e->state92++;
        }
        break;
    case 13:
        fn_800D8464(p, fn_8011825C(0x40));
        e->timer9C = 0;
        e->timer9E = 0;
        e->state92++;
    case 14:
        e->state92++;
    case 15:
        if (++e->timer9C > 0x1C2) {
            e->state92++;
        }
        break;
    case 16:
        e->timer9C = 0;
        e->state92++;
        e->timer9E = 0;
    case 17:
        if (++e->timer9C > 0x21C) {
            e->state92++;
        }
        break;
    case 18:
        e->timer9C = 0;
        e->state92++;
        e->timer9E = 0;
    case 19:
        if (++e->timer9C > 0x190) {
            c = fn_800F47C8(-1, 0x40307, 0x8D, 1, 0.0f, 0, 0.0f, 550.0f, p->position184.z, 0x202, 0);
            if (c != NULL) {
                fn_800EA618(&c->unk250, NULL, 0);
                c->flags8C |= 0x00040000;
                c->scale80 = 6.0f;
                c->value7C = 6.0f;
                c->value78 = 6.0f;
                c->value198 = PI / 2;
                e->valueA4 = 2.25f;
                e->objE4 = c;
                fx = fn_800C503C(0x12F, 0x2B, c->value84, 0);
                if (fx != NULL) {
                    fx->valueCA = 1;
                    fx->value88 = 0.01f;
                    fx->value98 = 0.2f;
                    link = &fx->link114;
                    link->count34 = 0xC8;
                    link->value36 = 3;
                    link->value38 = 6;
                    link->target3C = c;
                    link->value40 = 0;
                    fx->value10C = 0x01040100;
                }
                e->timer9C = 0;
                e->timer9E = 0;
                e->state92++;
            }
        }
        break;
    case 20:
        c->position184.y -= e->valueA4;
        if (++e->timer9C > 0xC8) {
            e->value198 = fn_800E28FC(0x4000000, 0, -1, 5, 0);
            lbl_803381B0->flagsA8C |= 0x8000;
            e->timer9C++;
            e->state92++;
        }
        break;
    case 21:
        if (fn_800E2A20(e->value198) != 0) {
            fn_800E2A5C(e->value198);
            lbl_803381B0->flagsA80 &= ~0x8000;
            fn_800F93A4(p, 0x37, 0, 1, 5);
            lbl_803381B0->flagsA8C &= ~0x8000;
            e->value198 = fn_800E28FC(0x14000000, -1, 0, 5, 0);
            c->flags8C = 0x307;
            c->value78 = c->value7C = c->scale80 = 1.2f;
            c->position.x = -16.0f;
            c->position.y = 0.0f;
            c->position.z = 0.0f;
            c->rotation.x = -0.5f;
            c->rotation.y = 0.21f;
            c->rotation.z = 0.23f;
            fn_800EA618(&c->unk250, p, 6);
            p->flags17C &= ~0x10000;
            p->flags17C |= 0x8000;
            p->flags17C &= ~0x4000;
            p->flags17C |= 0x2000;
            p->flags17C &= ~0x1800;
            e->timer9C = 0;
            e->state92++;
        }
        break;
    case 22:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(0.35f, 70.0f, 11995.0f, 0.22f, 4.71f, 80.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 0.3f;
        lbl_803381B0->value1C00 = 0.3f;
        if (e->timer9C > 0x3C) {
            lbl_803381B0->flagsA8C |= 0x8000;
        }
        if (++e->timer9C > 0x78) {
            GAME_WORDS->flagDFF0 = 1;
            lbl_803381B0->flagsA98 |= 0x100;
            fn_800F93A4(p, 0x2C, 0, 0, 0);
            p->angle194 = -1.47f;
            lbl_803381B0->flagsA8C &= ~0x8000;
            e->value198 = fn_800E28FC(0x14000000, -1, 0, 5, 0);
            c->position.y = 0.0f;
            c->position.z = 0.0f;
            c->value78 = c->value7C = c->scale80 = 1.2f;
            c->position.x = -16.0f;
            c->rotation.x = -0.5f;
            c->rotation.y = 0.21f;
            c->rotation.z = 0.23f;
            c->flags8C = 0x307;
            fn_800EA618(&c->unk250, p, 6);
            p->flags17C &= ~0x10000;
            p->flags17C |= 0x8000;
            p->flags17C &= ~0x4000;
            p->flags17C |= 0x2000;
            p->flags17C &= ~0x1800;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 90.0f, 12000.0f, 0.15f, 4.71f, 400.0f);
            e->state92++;
        }
        break;
    case 23:
        fn_800D8464(p, fn_8011825C(0x42));
        e->timer9C = 0;
        e->timer9E = 0;
        e->state92++;
    case 24:
        if (GAME_WORDS->value1B24 > 270.0f) {
            GAME_WORDS->value1B24 -= 0.4f;
        }
        if (e->timer9C == 0x10E) {
            fn_800F93A4(p, 0x2D, 0, 0, 0);
            p->flags17C &= ~0x10000;
            p->flags17C |= 0x8000;
            p->flags17C &= ~0x6000;
            p->flags17C |= 0x1000;
            p->flags17C &= ~0x800;
        }
        if (e->timer9C == 0x136) {
            lbl_803381B0->flagsA98 |= 0x00100000;
        }
        if (++e->timer9C > 0x1A4) {
            e->state92++;
        }
        break;
    case 25:
        fn_800F93A4(p, 6, 0, 0, 0);
        p->value7EC = 16.0f;
        e->value198 = fn_800E28FC(0x4000000, 0, -1, 0x1E, 0);
        e->state92++;
        break;
    case 26:
        GAME_WORDS->cameraTarget1AF4 = p->vector19C;
        GAME_WORDS->cameraTarget1AF4.y += 80.0f;
        p->position184.z += 4.0f;
        p->value7EC += 1.6f;
        if (p->position.y <= p->referenceY) {
            e->state92++;
        }
        break;
    case 27:
        fn_8018A220(0, 0, 0, 0.0f, 0.0f, 0.0f);
        break;
    }
}

/* Spawns three objects at the player's vector19C, then lowers Game's value1B10 by a growing angle
   until flagsA8C has 0x8000, and passes the three objects to fn_8012C1F8. States 1 to 3 of
   value1A0 fall through; the objects passed on are the ones held at entry. */
void fn_8012BFA0(Ctl *e) {
    Actor *p = PLAYER;
    Actor *a = e->objD8;
    Actor *b = e->objDC;
    Actor *c = e->objE0;

    switch (e->value1A0) {
    case 0:
        break;
    case 1: {
        GameVec3 pos = p->vector19C;
        Actor *o;

        o = fn_800F47C8(-1, 0x17, 0x87, 0, 0.0f, 0xFF, pos.x, pos.y, pos.z, 0x202, 0);
        e->objD8 = o;
        if (o != NULL) {
            o->flags2C4 |= 0x40000;
            o->alpha277 = 0;
        }
        o = fn_800F47C8(-1, 0x17, 0x88, 1, 0.0f, 0xFF, pos.x, pos.y, pos.z, 0x202, 0);
        e->objDC = o;
        if (o != NULL) {
            o->flags2C4 |= 0x40000;
            o->alpha277 = 0;
            o->value78 = 0.98f;
            o->scale80 = 0.98f;
        }
        o = fn_800F47C8(-1, 0x17, 0x88, 2, 0.0f, 0xFF, pos.x, pos.y, pos.z, 0x202, 0);
        e->objE0 = o;
        if (o != NULL) {
            o->flags2C4 |= 0x40000;
            o->alpha277 = 0;
            o->value78 = 0.96f;
            o->scale80 = 0.96f;
        }
        e->value1A0++;
    }
    case 2:
        fn_80003480();
        fn_800050EC(0, 2, 1);
        e->value1A0++;
    case 3:
        e->angleB0 += 0.01f;
        if (e->angleB0 > 0.6f) {
            e->angleB0 = 0.6f;
        }
        GAME_WORDS->value1B10 -= e->angleB0 * PI / 180.0f;
        if (lbl_803381B0->flagsA8C & 0x8000) {
            e->value1A0++;
        }
    case 4:
        fn_8012C1F8(a);
        fn_8012C1F8(b);
        fn_8012C1F8(c);
        break;
    }
}
