#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    GameEntity *entityD8;
} Ctl;

/* A flag word of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x144];
    u32 flags144;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

typedef struct {
    s32 parent;
    s32 type;
    s32 a;
    s32 b;
    f32 angle;
    s32 c;
    s32 d;
    f32 e;
    f32 f;
    u32 g;
    u32 h;
} Spawn;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} Extra;

typedef struct {
    s32 count;
    Spawn *spawn;
} SpawnList;

GameEntity *fn_800F49B4(s32);
GameEntity *fn_8009F844(s32);
GameEntity *fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8019CF9C(void *);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80129D10(s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
s32 fn_8018F640(void *, s32, s32, s32, s32, f32, f32, f32);
void fn_800EA618(void *, GameEntity *, int);
s32 fn_8019D630(void);
f32 fn_8019D704(void);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
void fn_8018E5C4(s32, s32, s32);
void fn_8018F10C(s32, GameVec3 *, s32, u32, s32, f32, f32);
void fn_8018A744(void *, s32);
void fn_8018D1FC(void *, s32, Extra *, SpawnList *, s32);

/* A scripted sequence keyed on the controller's state: each state waits for a flag, the timer,
   a limit on a value of the entity 0xCD or 0xAB, the entity 0x21's state (state 4) or fn_8018F640
   (state 6), then makes its calls and steps on. */
void fn_8014DAA8(Ctl *e) {
    GameEntity *a = fn_800F49B4(0x21);
    GameEntity *b = fn_800F49B4(0xCD);
    GameEntity *c = fn_8009F844(0xAB);

    switch (e->state90) {
    case 0:
        if (GAME_WORDS->flags144 & 0x10000000) {
            fn_800F47C8(-1, 0x40007, 0xCD, 0, 9, 0.0f, 0.0f, 7720.0f, 2500.0f, 0x1000202, 0);
            fn_8019CF9C(e);
        } else if (lbl_803381B0->flagsAB0 & 0x80000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x86, 3, 4);
            fn_8009FEC0(0x21, 4, 6);
            fn_8009FEC0(0xB6, 4, 6);
            fn_8009FEC0(0xCD, 4, 6);
            fn_8009FEC0(0x92, 3, 6);
            fn_8009FEC0(0x98, 3, 6);
            fn_800A0094(0x22D, 6);
            fn_800A0094(0x296, 6);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(1180.0f, 7696.0f, 496.0f, 0.01f, 5.52f, 590.0f);
            e->timerA4 = 0.0f;
            e->state90++;
        }
        break;
    case 1:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 30.0f) {
            e->timerA4 = 0.0f;
            fn_80129D10(1, 0x1D);
            e->state90++;
        }
        break;
    case 2:
        b->position184.x -= 10.0f;
        if (b->position184.x <= 0.0f) {
            b->position184.x = 0.0f;
            fn_80005378(2, 0x14, 20.0f);
            fn_80129D10(1, 0x1E);
            e->timerA4 = 0.0f;
            e->state90++;
        }
        break;
    case 3:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 30.0f) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1191.0f, 7249.0f, 1572.0f, 0.39f, 3.87f, 660.0f);
            fn_800FE8C0(a, 1, 2);
            e->state90++;
        }
        break;
    case 4:
        if (a->kind90 == 1 && a->state91 == 0) {
            e->timerA4 = 0.0f;
            e->state90++;
        }
        break;
    case 5:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 30.0f) {
            e->state90++;
        }
        break;
    case 6:
        if (fn_8018F640(e, -1, 0xFF, 0, 1, 7496.0f, 2930.0f, 0.0f) != 0) {
            e->state91 = 0;
            e->state90++;
        }
        break;
    case 7:
        if (lbl_803381B0->flagsA90 & 0x04000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x86, 3, 4);
            fn_8009FEC0(0x21, 4, 6);
            fn_8009FEC0(0xB6, 4, 6);
            fn_8009FEC0(0xCD, 4, 6);
            fn_800A0094(0x22D, 6);
            fn_800A0094(0x296, 6);
            if (c != NULL) {
                fn_800EA618(&c->unk250, b, -1);
                c->flags8C &= ~0x00040000;
                c->value7C4 = 0.0f;
                c->value7C8 = -80.0f;
                c->value7CC = 65.0f;
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1180.0f, 7696.0f, 496.0f, 0.01f, 5.52f, 590.0f);
            e->timerA4 = 0.0f;
            e->state90++;
        }
        break;
    case 8:
        c->value7CC -= 1.5f;
        if (c->value7CC <= 15.0f) {
            c->value7CC = 15.0f;
            fn_80005378(2, 0x14, 20.0f);
            fn_80129D10(1, 0x1F);
            e->timerA4 = 0.0f;
            e->state90++;
        }
        break;
    case 9:
        if (e->timerA4 >= 20.0f && !((s32)e->timerA4 & 2)) {
            c->transform.position.y = (s8)((s8)fn_8019D630() % 2) + -80.0f;
        }
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 30.0f) {
            c->transform.position.x = 0.0f;
            c->transform.position.y = -80.0f;
            c->transform.position.z = 15.0f;
            fn_80129D10(1, 0x1D);
            e->state90++;
        }
        break;
    case 10:
        b->position184.x += 10.0f;
        if (b->position184.x >= 400.0f) {
            b->position184.x = 400.0f;
            e->timerA4 = 0.0f;
            fn_80005378(2, 0x14, 20.0f);
            fn_80129D10(1, 0x1E);
            e->state90++;
        }
        break;
    case 11:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 30.0f) {
            fn_8018A744(e, 0);
            e->state90++;
        }
        break;
    }
}

/* While flag 0x10000000 is set it only makes the entity 0xC2 and calls fn_8019CF9C. Otherwise it is
   a sequence keyed on the controller's state: state 0 makes the entities 0x99 and 0xC2; state 1 makes
   an object whenever the whole part of the timer is a multiple of 5, but only while flagsAB0 has 0x40 (the
   timer runs only then too), and steps on when a flag of
   flagsA90 is set; state 2 runs the timer up to 60. */
void fn_8014E15C(Ctl *e) {
    GameVec3 position;
    GameEntity *entity;
    GameWorldObject *object;
    f32 step = lbl_803381B0->value52484;

    if (GAME_WORDS->flags144 & 0x10000000) {
        e->entityD8 = fn_800F47C8(-1, 0x40040007, 0xC2, 0, 9, 0.0f, 0.0f, 6874.0f, 2703.0f, 0x1000202, 0);
        fn_8019CF9C(e);
        return;
    }
    switch (e->state90) {
    case 0:
        entity = fn_8009F3C4(-1, 0x50160007, 0x99, 2, 9, 0.0f, 0.0f, 6874.0f, 2703.0f, 0x1000202, 0xFF, 0);
        if (entity != NULL) {
            entity->countA2 = 6;
        }
        e->entityD8 = fn_800F47C8(-1, 0x40040003, 0xC2, 0, 9, 0.0f, 0.0f, 6874.0f, 2703.0f, 0x1000202, 0);
        e->timerA4 = 0.0f;
        e->state90++;
        break;
    case 1:
        if (lbl_803381B0->flagsAB0 & 0x40) {
            e->timerA4 += step;
            if ((s32)e->timerA4 % 5 == 0) {
                position.x = 1245.0f;
                position.y = 6901.0f;
                position.z = fn_8019D704() * 50.0f + 698.0f;
                object = fn_800C513C(0x129, 0, &position);
                if (object != NULL) {
                    fn_800C52FC(object, 0, 0xF8, 0xC, 0, 0.96f, 2.0f, 0.04f, 0.0f);
                    object->vector58.y = 4.0f;
                    object->vector58.x = (s8)((s8)fn_8019D630() % 10) / 10.0f;
                    object->vector58.z = (s8)((s8)fn_8019D630() % 10) / 10.0f;
                }
            }
            fn_8018E5C4(2, 0x1A, 1);
        }
        if (lbl_803381B0->flagsA90 & 0x02000000) {
            e->entityD8->flags8C |= 4;
            fn_8018A344(3, 3);
            fn_8009FEC0(0x99, 4, 6);
            fn_8009FEC0(0xC2, 4, 6);
            fn_80005378(2, 0x14, 20.0f);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1245.0f, 6788.0f, 669.0f, 0.64f, 5.1f, 770.0f);
            e->timerA4 = 0.0f;
            e->state90++;
        }
        break;
    case 2:
        if (e->timerA4 <= 10.0f && !((s32)e->timerA4 & 5)) {
            position.x = 1245.0f;
            position.y = 6901.0f;
            position.z = 711.0f;
            fn_8018F10C(0x8254, &position, 0xB0, 4, 0xF, 3.0f, 10.0f);
            position.x = 1245.0f;
            position.y = 6901.0f;
            position.z = 711.0f;
            fn_8018F10C(0x8254, &position, 0xB0, 5, 0xA, 2.5f, 8.0f);
            position.x = 1245.0f;
            position.y = 6901.0f;
            position.z = 711.0f;
            fn_8018F10C(0x8254, &position, 0xB0, 3, 0x14, 1.5f, 12.0f);
        }
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 60.0f) {
            fn_8018A744(e, 0);
            e->state90++;
        }
        break;
    }
}

/* Calls fn_8018D1FC with one spawn record, or only fn_8019CF9C while flag 0x10000000 is set. */
void fn_8014E644(void *obj) {
    Spawn spawn = {-1, 0x6B707, 12, 0, 3.1415927f, 9, 0, 6500.0f, 2676.0f, 0x02100211, 0xFF000000};
    SpawnList list = {1, &spawn};
    Extra extra = {0x14000101, 0x003C0002, 0x200};
    if (GAME_WORDS->flags144 & 0x10000000) {
        fn_8019CF9C(obj);
    } else {
        fn_8018D1FC(obj, 1, &extra, &list, 0);
    }
}
