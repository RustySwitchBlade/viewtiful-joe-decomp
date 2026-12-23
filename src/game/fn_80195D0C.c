/* The sequence after a boss falls: the camera closes in, the boss's last words, the player's
   taunt and victory pose, the results screen and the fades, keyed on the controller's state.
   fn_80195D0C, the controller that drives it, comes first; their pools run back to back
   (0x8020D410..0x8020D424 and 0x8020D424..0x8020D470). */
#include "game.h"

#define PI 3.14159274f
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* The stage-clear controller's own fields. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90;
    u8 state91;
    u8 sub92;
    u8 sub93;
    u8 pad94[0xA0 - 0x94];
    s16 timerA0;
    s16 valueA2;
    u8 padA4[0xB8 - 0xA4];
    f32 valueB8;
    u8 padBC[0xCE - 0xBC];
    u8 stateCE;
    u8 padCF[0xD8 - 0xCF];
    struct Actor *objD8;
    struct Actor *objDC;
    struct Actor *objE0;
    struct Actor *objE4;
    u8 padE8[0x158 - 0xE8];
    struct Sprite *sprite158;
    u8 pad15C[0x198 - 0x15C];
    s32 value198;
    u8 pad19C[4];
    s16 value1A0;
    u8 pad1A2[4];
    s16 index1A6;
    s16 value1A8;
} Ctl;

/* The owner block an entity's 0x774 points at, and the block its 0x304 points at. */
typedef struct {
    u8 pad0[0xD0];
    u32 flagsD0;
} Owner;
typedef struct {
    u32 flags0;
} Link304;

/* The entity fields this file touches, by offset: the player and the 0x1270-byte entries of
   the stage's cast. */
typedef struct Actor {
    u8 pad0[0x84];
    u32 value84;
    u8 pad88[4];
    u32 flags8C;
    union {
        u32 word; /* kind << 24 | state << 16 */
        struct {
            u8 kind, state, b2, b3;
        } b;
    } w90;
    u8 pad94[0x98 - 0x94];
    u16 value98;
    u8 pad9A[2];
    s16 value9C;
    u8 pad9E[0xD4 - 0x9E];
    s16 valueD4;
    s16 valueD6;
    u8 padD8[0x104 - 0xD8];
    f32 value104;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    u8 pad190[4];
    f32 angle194;
    u8 pad198[0x277 - 0x198];
    u8 alpha277;
    u8 pad278[0x2C4 - 0x278];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 value2D4;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x304 - 0x2F0];
    Link304 *link304;
    u8 pad308[0x6EA - 0x308];
    s16 value6EA;
    u8 pad6EC[0x774 - 0x6EC];
    Owner *owner774;
    u8 pad778[0x796 - 0x778];
    u8 value796;
    u8 pad797[0x7DC - 0x797];
    f32 value7DC;
    u8 pad7E0[0xFAC - 0x7E0];
    s16 valueFAC;
    u16 valueFAE;
    u8 padFB0[0x1050 - 0xFB0];
    s16 value1050;
    u8 pad1052[0x10D2 - 0x1052];
    s16 value10D2;
    s16 value10D4;
    u8 pad10D6[2];
    f32 value10D8;
    u8 pad10DC[0x10E4 - 0x10DC];
    u8 value10E4;
    u8 pad10E5[0x1270 - 0x10E5];
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* A pair of signed shorts at player+0x5E8 the controller reads. */
typedef struct {
    u8 pad0[0x100];
    s16 value100;
} PlayerBlock;

/* A sprite (fn_800C5228). */
typedef struct Sprite {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0xC4 - 0x9C];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x222 - 0x110];
    u16 type222;
    u8 pad224[0x22C - 0x224];
    u32 flags22C;
} Sprite;

/* The anchor object an entity's value84 points at. */
typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} Anchor;

/* The world-object slot at Game+0xDF20 and the byte at Game+0xDFF0 after it. */
typedef struct {
    u32 flags;
    GameVec3 position;
    u8 pad10[0xD0 - 0x10];
    s8 flagD0;
} Marker;

/* Controller input words at lbl_8026E940. */
typedef struct {
    u8 pad0[4];
    u8 triggerLeft;
    u8 pad5[0x14 - 0x5];
    u32 held;
    u32 pressed;
    u32 released;
    u32 repeat;
} PadState;
extern PadState lbl_8026E940;

/* A grab table entry (as in fn_8002F578.c). */
typedef struct {
    u32 a;
    u32 b;
} GrabEntry;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    Actor *entities4;  /* 0x1270-byte entries */
    u8 pad8[0x104 - 0x8];
    u32 flags104;
    u8 pad108[0x160 - 0x108];
    s8 value160;
    u8 pad161[0xA88 - 0x161];
    u32 flagsA88;
    u8 padA8C[0x1AF4 - 0xA8C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0xDF20 - 0x1B0C];
    Marker markerDF20;
    u8 padDFF4[0x52484 - 0xDFF4];
    f32 value52484;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)
#define GAME lbl_803381B0
#define GW GAME_WORDS

void fn_80197504(void);
Anchor *fn_8019D610(u32, s32);
void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_801AF594(s32);
s32 fn_80129D10(s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_80196F44(Ctl *, s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
void fn_80194208(Actor *, f32, f32);
s32 fn_800FE6DC(Actor *, GrabEntry *, u8);
void fn_80197528(Ctl *);
void fn_801979EC(Ctl *);
void fn_8018A744(Ctl *, s32);
void fn_80005108(s32, s32);
void fn_800E0744(s32);
void fn_800FA434(void);
void fn_8019CAC0(Sprite *);
void fn_800FC5E0(s32);
Actor *fn_8009F8A4(s32, s32);


void fn_8009FEC0(s32, s32, s32);
void fn_8009FC80(void);
void fn_8019CF9C(Ctl *);
void fn_8019610C(Ctl *e);


/* Keeps only bits 0xC00 (the SDK's X and Y) of held and pressed, and clears them in released and repeat. */
#define PAD_KEEP_C00()              \
    pad->held &= 0xC00;             \
    pad->pressed &= 0xC00;          \
    pad->released &= ~0xC00;        \
    pad->repeat &= ~0xC00;

#define IS_KEPT(s) ((s)->type222 == 0x122 || (s)->type222 == 0x11F || (s)->type222 == 0x63 || (s)->type222 == 0xE)

/* The stage-clear controller: waits for the player to land near the boss, starts the
   sequence and runs fn_8019610C. On the active world objects it sets bit 0x40000 of
   flags22C while stateCE is 11 or less and clears it after that. IS_KEPT types with
   value98 of 10 or more are left alone. */
void fn_80195D0C(Ctl *e) {
    Actor *p = PLAYER;
    Marker *marker = &GW->markerDF20;
    PadState *pad = &lbl_8026E940;
    u32 *active = (u32 *)((u8 *)GAME + 0x4C2E0);
    Actor *o = NULL;
    Sprite *s;
    s32 state = e->state91;
    s32 i;
    f32 dz;

    switch (state) {
    case 0:
        if (p->position184.y == p->value2D4) {
            o = fn_8009F8A4(0, 2);
            if (o != NULL) {
                o->owner774->flagsD0 |= 0x1000;
                p->owner774->flagsD0 |= 0x1000;
                e->index1A6 = o->value98;
                dz = o->position184.z - p->position184.z;
                dz = ABS(dz);
                o->angle194 = PI;
                o->angle2EC = PI;
                pad->triggerLeft = 0;
                fn_80197504();
                if (dz < 160.0f && dz > 60.0f) {
                    e->state91++;
                }
            }
        }
        break;
    case 1:
        GAME->flagsA70 |= 0x08000000;
        fn_800FE8C0(p, 6, 0);
        fn_8009FEC0(0, 3, 6);
        fn_8009FEC0(0x38, 3, 6);
        pad->triggerLeft = 0;
        fn_80197504();
        if (p->value10E4 == 0) {
            fn_800E348C(p, 0x37, 0, 1, 10);
        } else {
            fn_800E348C(p, 0, 0, 1, 10);
        }
        e->state91++;
        break;
    case 2:
        fn_8019610C(e);
        if (e->stateCE <= 11) {
            o = fn_8009F8A4(0, 2);
            if (o != NULL) {
                o->owner774->flagsD0 |= 0x1000;
            }
            for (i = 0; i < GAME->worldObjectCount; i++) {
                if ((active[i >> 5] >> (i & 31)) & 1) {
                    s = (Sprite *)&GAME->worldObjects[i];
                    if (IS_KEPT(s) && s->value98 >= 10.0f) {
                        continue;
                    }
                    s->flags22C |= 0x40000;
                }
            }
        } else {
            for (i = 0; i < GAME->worldObjectCount; i++) {
                if ((active[i >> 5] >> (i & 31)) & 1) {
                    s = (Sprite *)&GAME->worldObjects[i];
                    if (IS_KEPT(s) && s->value98 >= 10.0f) {
                        continue;
                    }
                    s->flags22C &= ~0x40000;
                }
            }
        }
        break;
    case 3:
        GAME->flagsA8C &= ~0x08000000;
        GAME->flagsA8C &= ~0x40000;
        marker->flagD0 = e->valueA2;
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                s = (Sprite *)&GAME->worldObjects[i];
                if (IS_KEPT(s) && s->value98 >= 10.0f) {
                    continue;
                }
                s->flags22C &= ~0x40000;
            }
        }
        fn_8009FC80();
        fn_8019CF9C(e);
        break;
    }
}


/* The stage-clear sequence after a boss falls: the camera closes in, the boss's last words,
   the player's taunt and victory pose, the result screen and the fades, keyed on the
   controller's state. */
void fn_8019610C(Ctl *e) {
    f32 dist = GW->value52484;
    Actor *o = &GW->entities4[e->index1A6];
    Actor *p = PLAYER;
    PadState *pad = &lbl_8026E940;
    PlayerBlock *pb = (PlayerBlock *)((u8 *)p + 0x5E8);
    Marker *marker = &GW->markerDF20;
    f32 zero = 0.0f; /* unused; it puts 0.0 first in the constant pool, as in the original */
    GameVec3 pos3;
    GameVec3 pos = {256.0f, 224.0f, 0.0f};
    GameVec3 pos2 = {256.0f, 224.0f, 0.0f};
    GrabEntry grabs[4] = {{0x070B1004, 0xFF00FFFF}, {0x09120E04, 0xFF01FFFF}, {0x090B1104, 0xFF02FFFF}, {0x090C0F04, 0xFF01FFFF}};
    Anchor *anchor;
    Sprite *sprite;
    f32 dz;
    f32 d;

    switch (e->stateCE) {
    case 0:
        pad->triggerLeft = 0;
        fn_80197504();
        dz = p->position184.z - o->position184.z;
        GAME->flagsA78 |= 0x08000000;
        GAME->value1C00 = 0.5f;
        GAME->value1BFC = 0.5f;
        anchor = fn_8019D610(p->value84, 1);
        pos3 = anchor->position;
        fn_80003480();
        GW->cameraTarget1AF4 = pos3;
        GW->cameraPos1B00 = pos3;
        GW->cameraTarget1AF4.z = pos3.z - dz * 0.5f;
        GW->cameraPos1B00.z = pos3.z - dz * 0.5f;
        fn_800050EC(0, 0, 1);
        e->value198 = fn_800E28FC(0x4000000, 0, 0xFF, 0x14, 0);
        o->flags2C4 |= 0x00040000;
        p->flags2C4 |= 0x00040000;
        GW->entity0->flags2C4 |= 0x00040000;
        o->flags8C |= 0x00010000;
        marker->flags |= 1;
        marker->position = pos2;
        fn_801AF594(2);
        fn_80129D10(0, 0xAF);
        e->stateCE++;
        break;
    case 1:
        pad->triggerLeft = 0;
        fn_80197504();
        if (fn_800E2A20(e->value198) != 0) {
            fn_800E2A5C(e->value198);
            GAME->flagsA80 |= 0x8000;
            GAME->flagsA8C |= 0x08000000;
            GAME->flagsA98 |= 0x00200300;
            sprite = fn_800C5228(0x11F, 0, &pos, 0x400);
            if (sprite != NULL) {
                sprite->value98 = 14.0f;
                e->sprite158 = sprite;
                sprite->flagsD0 |= 8;
            }
            GAME->flagsA8C |= 0x00240000;
            e->flags8C |= 0x00010000;
            e->stateCE++;
        }
        break;
    case 2:
        pad->triggerLeft = 0;
        fn_80197504();
        if (o->w90.b.kind == 6) {
            break;
        }
        fn_800FE8C0(o, 1, 0x1A);
        o->angle194 = PI;
        o->angle2EC = PI;
        e->valueA2 = marker->flagD0;
        e->stateCE++;
        fn_800FE8C0(p, 1, 0);
        break;
    case 3:
        o->valueFAC = 0x7D0;
        o->value9C = 3;
        o->value1050 = 0x2EE0;
        o->value6EA = 0;
        if ((o->w90.word & 0xFFFF0000) != 0x011A0000) {
            fn_800FE8C0(o, 1, 0x1A);
        }
        p->value10D2 = 0;
        p->value10D4 = 0;
        fn_80196F44(e, 1);
        if (pad->triggerLeft > 0x50) {
            if (e->value1A8 == 0) {
                e->value1A8 = 1;
                switch (GW->value160) {
                case 0:
                    fn_80129D10(1, 0x21);
                    break;
                case 6:
                    fn_80129D10(1, 0x10);
                    break;
                case 7:
                    fn_80129D10(1, 0x12);
                    break;
                case 8:
                    fn_80129D10(1, 0x14);
                    break;
                }
            }
            o->alpha277 = 0xFA;
            o->flags8C |= 0x710;
            if (pad->pressed & 0xC00) {
                if (pad->pressed & 0x400) {
                    pad->held = 0x400;
                    pad->pressed = 0x400;
                }
                if (pad->pressed & 0x800) {
                    pad->held = 0x800;
                    pad->pressed = 0x800;
                }
            }
            PAD_KEEP_C00()
            marker->flagD0 = 3;
        } else {
            PAD_KEEP_C00()
            o->alpha277 = 0xB4;
            o->flags8C &= ~0x10;
            o->flags8C &= ~0x700;
            marker->flagD0 = 0;
        }
    case 4:
        if (pb->value100 <= 0) {
            break;
        }
        e->timerA0 = 0;
        if (!(GAME->flagsAA4 & 0x40000000)) {
            break;
        }
        o->value6EA = 1;
        e->stateCE = 5;
        o->flags8C |= 0x700;
        break;
    case 5:
        marker->flagD0 = 0;
        fn_80197504();
        if (e->timerA0++ > 0x50) {
            e->timerA0 = 0x50;
            GAME->flagsA80 &= ~0x02000000;
            GAME->flagsA80 &= ~0x00800000;
        }
        if (e->timerA0 == 0x14) {
            GAME->flagsA80 |= 0x02800000;
        }
        if (e->timerA0 == 0x15 || e->timerA0 == 0x19 || e->timerA0 == 0x1D || e->timerA0 == 0x21) {
            if (e->timerA0 == 0x15) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (o->w90.b.kind != 2) {
            pad->triggerLeft = 0;
            o->w90.b.state = 2;
            o->w90.b.kind = 1;
            o->w90.b.b2 = 1;
            o->w90.b.b3 = 1;
            fn_800E348C(o, 0xC, 0, 0x10, 0xF);
            o->value104 = 1.0f;
            o->angle194 = PI;
            o->angle2EC = PI;
            fn_800FE8C0(p, 6, 0);
            if (p->value10E4 == 0) {
                fn_800E348C(p, 0x37, 0, 1, 10);
            } else {
                fn_800E348C(p, 0, 0, 1, 10);
            }
            e->stateCE = 6;
        } else {
            pad->triggerLeft = 0x5A;
        }
        break;
    case 6:
        pad->triggerLeft = 0;
        fn_80197504();
        d = o->position184.z - p->position184.z;
        if (ABS(d) > 150.0f) {
            fn_80194208(o, dist, o->angle194);
        }
        if (o->w90.b.b2 > 2) {
            if (fn_800FE6DC(o, &grabs[o->w90.b.b3], o->value796) != 0) {
                o->value104 = 1.0f;
                o->flags8C &= ~0x2;
                e->timerA0 = 0;
                e->stateCE++;
            }
        }
        break;
    case 7:
        fn_80196F44(e, 0);
        if (pad->held & 0x00040004) {
            o->flags8C |= 2;
            fn_800FE8C0(o, 6, 0);
            fn_800E348C(o, 0x36, 0, 0x10, 1);
            fn_800FE8C0(p, 1, 0);
            pad->held = 0x00040004;
            pad->pressed = 0x00040004;
            e->stateCE++;
            marker->flagD0 = 3;
        } else {
            marker->flagD0 = 0;
        }
        break;
    case 8:
        fn_80129D10(0, 0x86);
        fn_80197504();
        GAME->flagsA80 &= ~0x02000000;
        fn_800FE8C0(p, 6, 0);
        e->stateCE++;
        break;
    case 9:
        marker->flagD0 = 0;
        fn_80197504();
        if (o->valueD4 < o->valueD6 - 1) {
            break;
        }
        fn_800FE8C0(o, 1, 7);
        fn_800FE8C0(p, 1, 0);
        e->stateCE++;
        break;
    case 10:
        o->flags8C |= 0x8000;
        o->value1050 = 0x2EE0;
        o->value7DC = 240.0f;
        fn_80196F44(e, 1);
        if (pad->triggerLeft > 0x50) {
            if (pad->pressed & 0xC00) {
                if (pad->pressed & 0x800) {
                    pad->held = 0x800;
                    pad->released &= ~0x800;
                    pad->repeat &= ~0x800;
                    pad->pressed = 0x800;
                    e->sub92 = 0;
                    p->value10D2 = 3;
                    p->value10D8 = 1.0f;
                } else if (pad->pressed & 0x400) {
                    pad->held = 0x400;
                    pad->released &= ~0x400;
                    pad->repeat &= ~0x400;
                    pad->pressed = 0x400;
                    e->sub92 = 1;
                    p->value10D4 = 0;
                    p->value10D8 = 1.0f;
                }
                e->valueA2 = 0;
                e->sub93 = 0;
                e->stateCE++;
            } else {
                fn_80197504();
            }
            marker->flagD0 = 3;
        } else {
            marker->flagD0 = 0;
            fn_80197504();
        }
        break;
    case 11:
        fn_80197504();
        switch (e->sub92) {
        case 1:
            fn_80197528(e);
            break;
        case 0:
            fn_801979EC(e);
            break;
        }
        break;
    case 12:
        sprite = e->sprite158;
        if (sprite != NULL) {
            sprite->valueC4 = 0.9f;
            sprite->value10C = 0x01040500;
            sprite->flags22C &= ~0x00040000;
        }
        e->value198 = fn_800E28FC(0x4000000, 0xFF, 0, 0x50, 0);
        GAME->flagsA8C &= ~0x00200000;
        GAME->flagsA98 &= ~0x00240700;
        GAME->flagsA80 &= ~0x8000;
        GAME->flagsA80 &= ~0x03800000;
        p->value104 = 1.0f;
        GW->entity0->value104 = 1.0f;
        GAME->flagsA8C &= ~0x08000000;
        GW->flagsA88 |= 0x00200000;
        GAME->flagsA70 &= ~0x08000000;
        GAME->flagsA8C &= ~0x00040000;
        fn_8018A744(e, 1);
        fn_80129D10(0, 0x84);
        fn_80005108(0, 1);
        GAME->flagsA78 &= ~0x08000000;
        fn_800E0744(0);
        p->owner774->flagsD0 &= ~0x1000;
        if (o != NULL) {
            if (o->owner774 != NULL) {
                o->owner774->flagsD0 &= ~0x1000;
            }
            o->flags8C &= ~0x00010000;
            o->valueFAC = o->valueFAE;
            o->flags2C4 &= ~0x00040000;
        }
        if (e->objD8 != NULL && e->objD8->owner774 != NULL) {
            e->objD8->owner774->flagsD0 &= ~0x1000;
        }
        if (e->objDC != NULL && e->objDC->owner774 != NULL) {
            e->objDC->owner774->flagsD0 &= ~0x1000;
        }
        if (e->objE0 != NULL && e->objE0->owner774 != NULL) {
            e->objE0->owner774->flagsD0 &= ~0x1000;
        }
        if (e->objE4 != NULL && e->objE4->owner774 != NULL) {
            e->objE4->owner774->flagsD0 &= ~0x1000;
        }
        if (e->objD8 != NULL) {
            e->objD8->flags2C4 &= ~0x00040000;
        }
        if (e->objDC != NULL) {
            e->objDC->flags2C4 &= ~0x00040000;
        }
        if (e->objE0 != NULL) {
            e->objE0->flags2C4 &= ~0x00040000;
        }
        if (e->objE4 != NULL) {
            e->objE4->flags2C4 &= ~0x00040000;
            if (e->objE4->link304 != NULL) {
                e->objE4->link304->flags0 |= 0x04000000;
            }
        }
        p->flags2C4 &= ~0x00040000;
        GW->entity0->flags2C4 &= ~0x00040000;
        fn_800FA434();
        e->stateCE++;
        break;
    case 13:
        e->stateCE++;
        break;
    case 14:
        if (fn_800E2A20(e->value198) != 0) {
            fn_800E2A5C(e->value198);
            e->stateCE++;
        }
        break;
    case 15:
        sprite = e->sprite158;
        if (sprite != NULL && sprite->type222 == 0x11F) {
            fn_8019CAC0(sprite);
        }
        GW->flags104 |= 0x10000000;
        marker->flags &= ~1;
        e->state91++;
        break;
    }
    if (GAME->flagsA70 & 0x08000000) {
        fn_800FC5E0(0);
    }
    if (e->stateCE >= 2 && e->stateCE <= 10 && e->value1A0 == 0) {
        o = fn_8009F8A4(0, 2);
        if (o != NULL) {
            dz = p->position184.z - o->position184.z;
            anchor = fn_8019D610(p->value84, 1);
            pos3 = anchor->position;
            GW->cameraTarget1AF4 = pos3;
            GW->cameraPos1B00 = pos3;
            GW->cameraTarget1AF4.y += e->valueB8;
            GW->cameraTarget1AF4.z = pos3.z - dz * 0.5f;
            GW->cameraPos1B00.z = pos3.z - dz * 0.5f;
        }
    }
}
