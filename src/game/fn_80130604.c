/* A sub-step of the stage script, keyed on the controller's state92, and the per-frame texture
   offsets of the linked models of kinds 0x87 and 0x88. The pool 0x80206978..0x802069A8 is
   this function's. */
#include "game.h"

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0xA2 - 0x93];
    s16 timerA2;
    u8 padA4[0xCD - 0xA4];
    u8 stateCD;
    u8 valueCE;
} Ctl;

/* The entity fields this file touches, by offset: the player, the spawned objects, the
   0xA88-byte actors of the stage's cast and the list linked through next784. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position60;
    GameVec3 rotation6C;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[4];
    u8 kind94;
    u8 type95;
    u8 pad96[0xA4 - 0x96];
    f32 offsetA4;
    f32 offsetA8;
    u8 padAC[0x178 - 0xAC];
    u32 flags178;
    u8 pad17C[0x184 - 0x17C];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x277 - 0x19C];
    u8 alpha277;
    u8 pad278[0x27C - 0x278];
    f32 matrix27C[3][4];
    u8 pad2AC[0x2C4 - 0x2AC];
    u32 flags2C4;
    u8 pad2C8[0x784 - 0x2C8];
    struct Actor *next784;
    u8 pad788[0x794 - 0x788];
    s8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0xA88 - 0x7AC];
} Actor;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    u8 pad4[4];
    Actor *actors8;   /* 0xA88-byte entries, count at 0x3C */
    u8 padC[0x3C - 0xC];
    u32 count3C;
    u8 pad40[0xA80 - 0x40];
    u32 flagsA80;
    u8 padA84[0xC84 - 0xA84];
    Actor *listC84;
    u8 padC88[0x19E8 - 0xC88];
    GameVec3 vector19E8;
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 vector1AB8;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

Actor *fn_800F49B4(s32);
Actor *fn_8009F844(s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8C0(Actor *, s32, s32);
s32 fn_800A42C4(Actor *, u32, s32, u32, s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Actor *fn_800F47C8(s32, s32, s32, s32, f32, s32, f32, f32, f32, s32, s32);
void fn_8019C7CC(Actor *);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);

/* State 0 waits for valueCE, state 1 spawns the kind-6 object and three others after a 90-frame
   timer, states 2 and 3 remove the cast's actors of kinds 0x87 and 0x88 once stateCD passes 2.
   Every call then advances the offsets of the list's entries and rebuilds their matrices. */
void fn_80130604(Ctl *e) {
    GameVec3 out;
    GameVec3 pos;
    Actor *p = PLAYER;
    Actor *o;

    switch (e->state92) {
    case 0:
        if (e->valueCE > 1) {
            e->timerA2 = 90;
            e->state92++;
        }
        break;
    case 1:
        if (--e->timerA2 < 0) {
            o = fn_800F49B4(0x8D);
            if (o != NULL) {
                o->flags2C4 &= ~0x00040000;
            }
            o = fn_800F49B4(0x8E);
            if (o != NULL) {
                o->flags2C4 &= ~0x00040000;
            }
            o = fn_800F49B4(0x8F);
            if (o != NULL) {
                o->flags2C4 &= ~0x00040000;
            }
            p->flags2C4 &= ~0x00040000;
            GW->entity0->flags2C4 &= ~0x00040000;
            if (fn_8009F844(6) == NULL) {
                fn_8009F3C4(-1, 0x6B707, 6, 5, 0xFF, 3.1415927f, p->position184.x, p->position184.y,
                            p->position184.z + 400.0f, 0x100201, 0xFF, 0);
            }
            o = fn_8009F844(6);
            if (o != NULL) {
                o->flags2C4 &= ~0x00040000;
                o->flags7A8 |= 0x20;
            }
            GW->flagsA80 &= ~0x00020000;
            if (o != NULL) {
                GW->flagsA80 &= ~0x00800000;
                fn_800FE8C0(o, 6, 0);
                fn_800A42C4(o, 0x80000004, 0, 1, 0);
                o->rotation190.y = -2.0943952f;
                o->position184 = o->position60 = p->position184;
                o->position184.z = p->position184.z + 400.0f;
                o->position184.y = 280.0f;
            }
            pos = p->position184;
            pos.y += 400.0f;
            pos.z += 340.0f;
            fn_800067D0(p->group794, 0x80000, &pos, &p->rotation190, NULL, &out, NULL, 0);
            o = fn_800F47C8(-1, 7, 0x87, 0, 0.0f, 0xFF, out.x, out.y, out.z, 0x202, 0);
            if (o != NULL) {
                o->alpha277 = 0x80;
                o->flags8C |= 0x10;
            }
            pos.z += 10.0f;
            fn_800067D0(p->group794, 0x80000, &pos, &p->rotation190, NULL, &out, NULL, 0);
            o = fn_800F47C8(-1, 7, 0x88, 0, 0.0f, 0xFF, out.x, out.y, out.z, 0x202, 0);
            if (o != NULL) {
                o->alpha277 = 0x80;
                o->flags8C |= 0x10;
            }
            pos.z += 10.0f;
            fn_800067D0(p->group794, 0x80000, &pos, &p->rotation190, NULL, &out, NULL, 0);
            o = fn_800F47C8(-1, 7, 0x88, 1, 0.0f, 0xFF, out.x, out.y, out.z, 0x202, 0);
            if (o != NULL) {
                o->alpha277 = 0x80;
                o->flags8C |= 0x10;
            }
            e->state92++;
            e->timerA2 = 60;
        }
        break;
    case 2:
        if (--e->timerA2 < 0) {
            e->state92++;
        }
        /* fall through */
    case 3:
        if (e->stateCD > 2) {
            o = fn_8009F844(6);
            if (o != NULL) {
                o->flags7A8 |= 0x80000000;
            }
            for (o = GW->actors8; o < GW->actors8 + GW->count3C; o++) {
                if (o->kind94 == 0x87 || o->kind94 == 0x88) {
                    fn_8019C7CC(o);
                }
            }
        }
        break;
    }

    for (o = GW->listC84; o != NULL; o = o->next784) {
        if (o->kind94 == 0x87) {
            o->rotation6C.y = fn_800E91BC(&GW->vector1AB8, &GW->vector19E8);
            o->flags178 |= 0x10;
            o->offsetA4 += 0.01f;
            if (o->offsetA4 > 1.0f) {
                o->offsetA4 = 0.0f;
            }
            PSMTXTrans(o->matrix27C, -o->offsetA4, -o->offsetA4, 1.0f);
        }
        if (o->kind94 == 0x88 && o->type95 == 0) {
            o->rotation6C.y = fn_800E91BC(&GW->vector1AB8, &GW->vector19E8);
            o->flags178 |= 0x10;
            o->offsetA4 += 0.005f;
            if (o->offsetA4 > 1.0f) {
                o->offsetA4 = 0.0f;
            }
            PSMTXTrans(o->matrix27C, 0.0f, -o->offsetA4, 1.0f);
        }
        if (o->kind94 == 0x88 && o->type95 == 1) {
            o->rotation6C.y = fn_800E91BC(&GW->vector1AB8, &GW->vector19E8);
            o->flags178 |= 0x10;
            o->offsetA4 += 0.002f;
            if (o->offsetA4 > 1.0f) {
                o->offsetA4 = 0.0f;
            }
            o->offsetA8 += 0.001f;
            if (o->offsetA8 > 1.0f) {
                o->offsetA8 = 0.0f;
            }
            PSMTXTrans(o->matrix27C, o->offsetA8, -o->offsetA4, 1.0f);
        }
    }
}
