#include "game.h"

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0xA2];
    s16 stateA2;
    u8 padA4[0xA14 - 0xA4];
    u32 flagsA14;
} Actor;

/* The Game field this function uses. */
typedef struct {
    u8 pad0[0xAB0];
    u32 flagsAB0;
} Work;
#define WORK ((Work *)lbl_803381B0)

typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0x9E - 0x91];
    s16 timer9E;
    u8 padA0[0xD8 - 0xA0];
    Actor *actorD8;
    Actor *actorDC;
    Actor *actorE0;
    Actor *actorE4;
    Actor *actorE8;
} Scene;

Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
Actor *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_8013638C(Scene *);
void fn_8018A744(Scene *, s32);

/* State machine on state90: 0 waits for a Game flag and creates five actors, 1 drives actorE8 from the 0x10000000 flag of
   the other four, 10 counts timer9E past 120 and returns to 1. */
void fn_801360DC(Scene *scene)
{
    Actor *actorD8 = scene->actorD8;
    Actor *actorDC = scene->actorDC;
    Actor *actorE0 = scene->actorE0;
    Actor *actorE4 = scene->actorE4;
    Actor *actorE8 = scene->actorE8;

    switch (scene->state90) {
    case 0:
        if (WORK->flagsAB0 & 0x10000000) {
            scene->actorD8 = fn_8009F3C4(-1, 0x6B707, 0x82, 0, 0xFF, 0.0f, 0.0f, -2200.0f, 21000.0f, 0x202, 0xFF, 0);
            scene->actorDC = fn_8009F3C4(-1, 0x6B707, 0x82, 0, 0xFF, 0.0f, 0.0f, -2200.0f, 21450.0f, 0x202, 0xFF, 0);
            scene->actorE0 = fn_8009F3C4(-1, 0x6B707, 0x82, 0, 0xFF, 0.0f, 0.0f, -2200.0f, 21900.0f, 0x202, 0xFF, 0);
            scene->actorE4 = fn_8009F3C4(-1, 0x6B707, 0x82, 0, 0xFF, 0.0f, 0.0f, -2200.0f, 22350.0f, 0x202, 0xFF, 0);
            scene->actorE8 = fn_800F47C8(-1, 0x40007, 0xBA, 0, 0xFF, -1.5707964f, 0.0f, -2200.0f, 22700.0f, 0x202, 0);
            scene->state90++;
        }
        break;
    case 1:
        if ((actorD8->flagsA14 & 0x10000000) && (actorDC->flagsA14 & 0x10000000) && (actorE0->flagsA14 & 0x10000000)
            && (actorE4->flagsA14 & 0x10000000) && actorE8->stateA2 == 0) {
            fn_8013638C(scene);
            fn_800FE8C0(actorE8, 1, 1);
            scene->state90 = 10;
        }
        if ((!(actorD8->flagsA14 & 0x10000000) || !(actorDC->flagsA14 & 0x10000000)
             || !(actorE0->flagsA14 & 0x10000000) || !(actorE4->flagsA14 & 0x10000000)) && actorE8->stateA2 == 1) {
            fn_8013638C(scene);
            fn_800FE8C0(actorE8, 1, 2);
            scene->state90 = 10;
        }
        break;
    case 10:
        if (++scene->timer9E > 120) {
            fn_8018A744(scene, 0);
            scene->state90 = 1;
        }
        break;
    }
}
