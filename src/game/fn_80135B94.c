#include "game.h"

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0xA2];
    s16 stateA2;
    u8 padA4[0x184 - 0xA4];
    GameVec3 position184;
    u8 pad190[0x19C - 0x190];
    GameVec3 position19C;
    u8 pad1A8[0xA14 - 0x1A8];
    u32 flagsA14;
} Actor;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* The Game fields this function uses. */
typedef struct {
    u8 pad0[0xA80];
    u32 flagsA80;
    u8 padA84[0xA90 - 0xA84];
    u32 flagsA90;
    u8 padA94[0xA98 - 0xA94];
    u32 flagsA98;
    u8 padA9C[0xAB0 - 0xA9C];
    u32 flagsAB0;
    u8 padAB4[0xDF20 - 0xAB4];
    Marker markerDF20;
} Work;
#define WORK ((Work *)lbl_803381B0)

typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0x9E - 0x92];
    s16 timer9E;
    u8 padA0[0xA4 - 0xA0];
    f32 valueA4;
    u8 padA8[0xD8 - 0xA8];
    Actor *actorD8;
    Actor *actorDC;
    Actor *actorE0;
} Scene;

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009FEC0(s32, s32, s32);
Actor *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_8018A344(s32, s32);
void fn_8018A744(Scene *, s32);
void fn_8019D768(GameVec3, GameVec3 *);

/* Two state machines on one scene. state90 creates three actors, then drives actorDC and the bit pairs 0xC0000000 and
   0x30000000 of flagsA90 from actorD8's flags; state91 waits for the upper bit of a pair to be set alone, runs two timed
   steps and sets the lower one. */
void fn_80135B94(Scene *scene)
{
    Actor *player = (Actor *)&lbl_802C6280;
    Actor *actorD8 = scene->actorD8;
    Actor *actorDC = scene->actorDC;
    Marker *marker = &WORK->markerDF20;

    switch (scene->state90) {
    case 0:
        scene->actorD8 = fn_8009F3C4(-1, 0x6B707, 0x8F, 0, 0xFF, 0.0f, 0.0f, 0.0f, 800.0f, 0x202, 0xFF, 0);
        scene->actorDC = fn_800F47C8(-1, 0x40007, 0xBA, 0, 0xFF, -1.5707964f, 0.0f, -200.0f, 4070.0f, 0x202, 0);
        scene->actorE0 = fn_800F47C8(-1, 0x40007, 0x75, 0, 0xFF, 0.0f, 0.0f, 230.0f, 800.0f, 0x202, 0);
        scene->valueA4 = 0.0f;
        scene->state90++;
        break;
    case 1:
        if ((actorD8->flagsA14 & 0x40000000) && actorDC->stateA2 == 0) {
            if (WORK->flagsA90 & 0x40000000) {
                fn_800FE8C0(actorDC, 1, 1);
            } else {
                WORK->flagsA90 |= 0x80000000;
            }
            WORK->flagsA90 |= 0x04000000;
        }
        if (!(actorD8->flagsA14 & 0x40000000) && actorDC->stateA2 == 1) {
            if (WORK->flagsA90 & 0x10000000) {
                fn_800FE8C0(actorDC, 1, 2);
            } else {
                WORK->flagsA90 |= 0x20000000;
            }
        }
        if ((player->position184.z > 4200.0f || (WORK->flagsAB0 & 0x200000)) && (actorD8->flagsA14 & 0x40000000)
            && actorDC->stateA2 == 1) {
            fn_800FE8C0(actorD8, 1, 3);
            if (WORK->flagsA90 & 0x10000000) {
                fn_800FE8C0(actorDC, 1, 2);
            } else {
                WORK->flagsA90 |= 0x20000000;
            }
        }
        break;
    }

    switch (scene->state91) {
    case 0:
        if ((WORK->flagsA90 & 0xC0000000) == 0x80000000 || (WORK->flagsA90 & 0x30000000) == 0x20000000) {
            fn_8018A344(3, 3);
            WORK->flagsA98 |= 0x1000;
            fn_8009FEC0(0x8E, 3, 6);
            fn_8009FEC0(0x8F, 3, 6);
            fn_8009FEC0(0xBA, 4, 6);
            fn_8009FEC0(0xC0, 4, 6);
            WORK->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(6970.0f, 100.0f, 693.5f, 0.1f, 4.89f, 310.0f);
            scene->timer9E = 0;
            scene->state91++;
        }
        break;
    case 1:
        if ((WORK->flagsA90 & 0xC0000000) == 0x80000000) {
            GameVec3 position = actorD8->position19C;

            position.y += 100.0f;
            marker->flags |= 1;
            fn_8019D768(position, &marker->position);
            WORK->flagsA98 |= 0x100;
        }
        if (++scene->timer9E > 60) {
            if ((WORK->flagsA90 & 0xC0000000) == 0x80000000) {
                fn_800FE8C0(actorDC, 1, 1);
            }
            if ((WORK->flagsA90 & 0x30000000) == 0x20000000) {
                fn_800FE8C0(actorDC, 1, 2);
            }
            if ((WORK->flagsA90 & 0xC0000000) == 0x80000000) {
                marker->flags &= ~1;
                WORK->flagsA98 &= ~0x100;
            }
            WORK->flagsA80 |= 0x820000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(5949.92f, 0.5f, 3000.71f, 0.3f, 2.3f, 590.0f);
            scene->timer9E = 0;
            scene->state91++;
        }
        break;
    case 2:
        if (++scene->timer9E > 120) {
            if ((WORK->flagsA90 & 0xC0000000) == 0x80000000) {
                WORK->flagsA90 |= 0x40000000;
            }
            if ((WORK->flagsA90 & 0x30000000) == 0x20000000) {
                WORK->flagsA90 |= 0x10000000;
            }
            fn_8018A744(scene, 0);
            scene->state91 = 0;
        }
        break;
    }
}
