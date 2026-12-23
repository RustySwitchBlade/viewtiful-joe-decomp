/* A step of fn_8019610C's sequence (stateCE 11, sub92 1), keyed on the controller's sub93:
   0 moves the player along z until its valueF4 nears valueFC and spawns two actors, 1 sets the
   camera target from the player and waits, 2 counts frames once the actor in objE4 is in kind 2
   and moves the controller to its next state when the timer runs out. */
#include "game.h"

/* The owner block an entity's 0x774 points at. */
typedef struct {
    u8 pad0[0xD0];
    u32 flagsD0;
} Owner;

/* The entity fields this function touches: the player and the 0x1270-byte entries of the
   stage's cast. */
typedef struct Actor {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 pad91[0xF4 - 0x91];
    f32 valueF4;
    u8 padF8[0xFC - 0xF8];
    f32 valueFC;
    u8 pad100[0x104 - 0x100];
    f32 value104;
    u8 pad108[0x178 - 0x108];
    u32 flags178;
    u8 pad17C[0x184 - 0x17C];
    GameVec3 position184;
    u8 pad190[0x19C - 0x190];
    GameVec3 vector19C;
    u8 pad1A8[0x2C4 - 0x1A8];
    u32 flags2C4;
    u8 pad2C8[0x304 - 0x2C8];
    u32 *flags304;
    u8 pad308[0x774 - 0x308];
    Owner *owner774;
    u8 pad778[0x831 - 0x778];
    u8 value831;
    u8 pad832[0x1270 - 0x832];
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* The stage-clear controller's fields this function uses. */
typedef struct {
    u8 pad0[0x93];
    u8 sub93;
    u8 pad94[0x9C - 0x94];
    s16 value9C;
    u8 pad9E[0xA0 - 0x9E];
    s16 timerA0;
    s16 valueA2;
    u8 padA4[0xCE - 0xA4];
    u8 stateCE;
    u8 padCF[0xE0 - 0xCF];
    Actor *objE0;
    Actor *objE4;
    u8 padE8[0x1A6 - 0xE8];
    s16 index1A6;
} Ctl;

/* Controller input block at lbl_8026E940 (as in fn_80195D0C.c). */
typedef struct {
    u8 pad0[4];
    u8 triggerLeft;
    u8 pad5[0x14 - 0x5];
    u32 held;
} PadState;
extern PadState lbl_8026E940;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    Actor *entities4; /* 0x1270-byte entries */
    u8 pad8[0x1AF4 - 0x8];
    GameVec3 cameraTarget1AF4;
    u8 pad1B00[0x1B28 - 0x1B00];
    f32 value1B28;
} GameWords;
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)

s32 fn_80129D10(s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800FA450(Actor *, s32);
void fn_800FE8C0(Actor *, s32, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);

void fn_80197528(Ctl *e) {
    Actor *o = &GW->entities4[e->index1A6];
    Actor *p = PLAYER;
    PadState *pad = &lbl_8026E940;

    switch (e->sub93) {
    case 0:
        pad->triggerLeft = 0x5A;
        p->position184.z += 0.15f;
        e->valueA2++;
        if (o->kind90 != 1 && o->kind90 != 7) {
            e->valueA2++;
        }
        if (e->valueA2 == 0x15) {
            fn_80129D10(0, 0xB6);
        }
        if (e->valueA2 == 0x15 || e->valueA2 == 0x19 || e->valueA2 == 0x1D || e->valueA2 == 0x23) {
            if (e->valueA2 == 0x3D) { /* never true here; the original has the test */
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            fn_800FA450(p, 1);
        }
        if (e->valueA2 == 0x3D || e->valueA2 == 0x41 || e->valueA2 == 0x45 || e->valueA2 == 0x4B) {
            if (e->valueA2 == 0x3D) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            fn_800FA450(p, 1);
        }
        if (p->valueF4 >= p->valueFC - 18.0f) {
            o->value104 = 1.0f;
            fn_800FE8C0(o, 2, 4);
            o->flags8C &= ~2;
            GAME->flagsA80 |= 0x03000000;
            o = fn_8009F3C4(-1, 0x6B707, 0x38, 0, 0, 3.1415927f, p->position184.x, p->position184.y + 250.0f,
                            p->position184.z + 300.0f, 0x202, p->value831, 0);
            if (o != NULL) {
                o->owner774->flagsD0 |= 0x1000;
                o->flags178 |= 0x10000;
                o->flags2C4 |= 0x40000;
                if (o->flags304 != NULL) {
                    *o->flags304 &= ~0x04000000;
                }
                e->objE4 = o;
            }
            o = fn_8009F3C4(-1, 0x6B707, 0, 0, 0, 3.1415927f, p->position184.x, p->position184.y,
                            p->position184.z + 300.0f, 0x100501, p->value831, 0);
            if (o != NULL) {
                o->owner774->flagsD0 |= 0x1000;
                fn_800FE8C0(o, 6, 0);
                o->flags178 |= 0x10000;
                o->flags2C4 |= 0x40000;
                e->objE0 = o;
            }
            e->value9C = 0;
            e->sub93++;
            e->valueA2 = 0;
        }
        break;
    case 1:
        pad->triggerLeft = 0;
        GAME->flagsA78 |= 0x08000000;
        GAME->value1BFC = 0.5f;
        GAME->value1C00 = 0.5f;
        GW->cameraTarget1AF4.x = p->vector19C.x;
        GW->cameraTarget1AF4.y = p->vector19C.y + 100.0f;
        GW->cameraTarget1AF4.z = p->vector19C.z + 200.0f;
        if (GW->value1B28 < 50.0f) {
            GW->value1B28 += 0.33333334f;
        }
        if (--e->timerA0 < 0) {
            e->timerA0 = 100;
            o->flags8C |= 2;
            e->sub93++;
        }
        break;
    case 2:
        if (e->objE4->kind90 == 2) {
            e->value9C = 1;
        }
        if (e->value9C != 0) {
            e->valueA2++;
        }
        if (e->valueA2 == 1 || e->valueA2 == 5 || e->valueA2 == 9 || e->valueA2 == 13) {
            GAME->flagsA80 |= 0x00800000;
            if (e->valueA2 == 1) {
                fn_80129D10(0, 0x86);
            }
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (e->valueA2 > 20) {
            GAME->flagsA80 &= ~0x00800000;
        }
        pad->triggerLeft = 0;
        if (--e->timerA0 < 0) {
            e->stateCE++;
        }
        break;
    }
}
