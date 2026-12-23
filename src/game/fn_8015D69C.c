#include "game.h"

/* The entity fields this function uses; the array's stride gives the size. */
typedef struct {
    u8 pad0[0x94];
    u8 value94;
    u8 pad95[0x1270 - 0x95];
} Actor;

typedef struct {
    u8 pad0[0x4];
    Actor *actors;
    u8 pad8[0x38 - 0x8];
    u32 actorCount;
    u8 pad3C[0x128 - 0x3C];
    u32 flags128;
    u8 pad12C[0xAB0 - 0x12C];
    u32 flagsAB0;
    u8 padAB4[0xC5C - 0xAB4];
    u32 flagsC5C;
} GameWork;

typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0x9C - 0x91];
    s16 timer9C;
} StageCtl;

#define WORK ((GameWork *)lbl_803381B0)

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009F65C(s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800FE8D8(Actor *, s32, s32, s32, s32);
void fn_8018A344(s32, s32);
void fn_8018A744(StageCtl *, s32);
void fn_8019CF9C(StageCtl *);

/* A state machine on state90. State 0 goes straight to fn_8019CF9C if bit 0x20000000 of flags128 is set; otherwise it
   waits for the same bit of flagsAB0, makes two fn_8009F3C4 calls and calls fn_800FE8D8 on every actor whose value94
   is 8. State 1 sets bit 0x80000000 of flagsC5C and calls fn_800FE8D8 on the same actors with other arguments once
   timer9C passes 20; state 2 ends with fn_8019CF9C once it passes 60. */
void fn_8015D69C(StageCtl *e) {
    Actor *actor;

    switch (e->state90) {
    case 0:
        if (WORK->flags128 & 0x20000000) {
            fn_8019CF9C(e);
        } else if (WORK->flagsAB0 & 0x20000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(8, 3, 6);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(-3.54f, -31.38f, 272.93f, -0.06f, 3.8f, 490.0f);
            fn_8009F65C(1);
            fn_8009F3C4(-1, 0x6B707, 8, 0, 0xFF, 3.1415927f, 0.0f, -141.0f, 4300.0f, 0x202, 0xFF, 0);
            fn_8009F3C4(-1, 0x6B707, 8, 0, 0xFF, 3.1415927f, 0.0f, -141.0f, 4500.0f, 0x202, 0xFF, 0);
            for (actor = WORK->actors; actor < WORK->actors + WORK->actorCount; actor++) {
                if (actor->value94 == 8) {
                    fn_800FE8D8(actor, 6, 0, 0, 0);
                }
            }
            e->timer9C = 0;
            e->state90++;
        }
        break;
    case 1:
        if (e->timer9C++ > 20) {
            WORK->flagsC5C |= 0x80000000;
            for (actor = WORK->actors; actor < WORK->actors + WORK->actorCount; actor++) {
                if (actor->value94 == 8) {
                    fn_800FE8D8(actor, 1, 0xC, 2, 0);
                }
            }
            e->timer9C = 0;
            e->state90++;
        }
        break;
    case 2:
        if (e->timer9C++ > 60) {
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}
