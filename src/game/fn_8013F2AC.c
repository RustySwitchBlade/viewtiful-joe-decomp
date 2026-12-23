#include "game.h"

/* The object's fields this function touches, by offset. */
typedef struct Scene {
    u8 pad0[0xD8];
    s32 handleD8; /* what fn_800F47C8 returned */
    u8 padDC[0x198 - 0xDC];
    u32 flags198; /* copy of flagsC58, taken when value1BC8 changes */
    u8 pad19C[0x1A0 - 0x19C];
    s16 done1A0;
    s16 done1A2;
} Scene;

/* Words of Game that game.h does not name. */
typedef struct GameWords {
    u8 pad0[0x118];
    u32 flags118;
    u8 pad11C[0x144 - 0x11C];
    u32 flags144;
    u8 pad148[0x52424 - 0x148];
    f32 value52424;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_8009F65C(s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
GameEntity *fn_8009F844(s32);
s32 fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
GameEntity *fn_8011C894(s32);
s32 fn_8018A114(void *, s32);
void fn_8018B500(s32, s32, s32);
void fn_8018E5C4(s32, s32, s32);
void fn_8018EC5C(s32, s32);
void fn_8019263C(void);

/* Applies changed flagsC58 bits to value1BC8 and value1BA8, then spawns the 0x24 and 0x88 entities whose conditions
   hold; done1A0 and done1A2 let their groups spawn once. */
void fn_8013F2AC(Scene *scene) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *o;
    GameEntity *part;
    f32 z = 0.0f; /* matching aid: puts 0.0f first in the constant pool */

    if (lbl_803381B0->flagsC58 & 0x40000000) {
        if (lbl_803381B0->flagsAB0 & 0x80000000) {
            fn_8009F65C(1);
            scene->flags198 = lbl_803381B0->flagsC58;
            lbl_803381B0->value1BC8 = 90.0f;
        }
    }
    if (!(lbl_803381B0->flagsC58 & 0x40000000) && (scene->flags198 & 0x40000000)) {
        scene->flags198 = lbl_803381B0->flagsC58;
        lbl_803381B0->value1BC8 = 0.0f;
    }
    if (lbl_803381B0->flagsC58 & 0x20000000) {
        o = fn_8009F844(6);
        if (o != NULL) {
            if (fn_8018A114(&o->vector19C, 1)) {
                o->flags8C |= 0x1000;
            } else {
                o->flags8C &= ~0x1000;
            }
        }
    }
    if (lbl_803381B0->flagsC58 & 0x2000000) {
        if (fn_8009F844(0) == NULL) {
            fn_8018B500(0x2B, 3, 1);
        }
    }
    if (lbl_803381B0->flagsC58 & 0x4000000) {
        if (lbl_803381B0->flagsAB0 & 0x8000000) {
            scene->flags198 = lbl_803381B0->flagsC58;
            lbl_803381B0->value1BA8 = 50.0f;
            lbl_803381B0->value1BC8 = 90.0f;
        }
    }
    if (!(lbl_803381B0->flagsC58 & 0x4000000) && (scene->flags198 & 0x4000000)) {
        scene->flags198 = lbl_803381B0->flagsC58;
        lbl_803381B0->value1BA8 = 0.0f;
        lbl_803381B0->value1BC8 = 0.0f;
    }
    if (GAME_WORDS->flags118 & 0x800) {
        lbl_803381B0->flagsC5C |= 0x1000000;
    }
    if (!(GAME_WORDS->flags144 & 0x1000000) && (lbl_803381B0->flagsC58 & 0x1000000)) {
        fn_8018E5C4(0, 0x17, 0);
        GAME_WORDS->value52424 = -740.0f;
        fn_8018EC5C(0x17, 0);
        part = fn_8011C894(0xAB);
        if (part != NULL) {
            part->flags8C &= ~4;
            part->flags7A8 &= ~0x20;
        }
        part = fn_8011C894(0xAC);
        if (part != NULL) {
            part->flags8C &= ~4;
            part->flags7A8 &= ~0x20;
        }
        fn_8019263C();
        z = player->position184.z - 11000.0f;
        if (z < 2700.0f && z > 0.0f) {
            o = fn_8009F844(0x24);
            if (o == NULL) {
                o = fn_8009F3C4(-1, 0x6B707, 0x24, 0, 0xFF, 0.0f, 0.0f, 0.0f, player->position184.z - 1400.0f,
                                0x100201, 0xFF, 0);
                if (o != NULL) {
                    o->state91 = 1;
                }
            } else if (o->owner1060->position184.z > 19600.0f) {
                o->flags7A8 |= 0x80000000;
            }
        }
    }
    if (GAME_WORDS->flags144 & 0x1000000) {
        if (scene->handleD8 == 0) {
            scene->handleD8 = fn_800F47C8(-1, 0x40003, 0x5A, 0, 0xFF, 3.1415927f, 0.0f, 1500.0f, 19680.0f, 0x202, 0);
        }
        o = fn_8009F844(0x24);
        if (o != NULL && scene->done1A0 == 0 && (GAME_WORDS->flags118 & 0x20)) {
            z = o->owner1060->position184.z;
            if (!(GAME_WORDS->flags118 & 0x10)) {
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0xFF, 0.0f, 0.0f, 40.0f, z - 300.0f, 0x1000202, 0x55, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0xFF, 0.0f, 0.0f, 40.0f, z - 150.0f, 0x1000202, 0x56, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0xFF, 0.0f, 0.0f, 40.0f, z + 150.0f, 0x1000202, 0x55, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0xFF, 0.0f, 0.0f, 40.0f, z + 300.0f, 0x1000202, 0x56, 0);
                scene->done1A0 = 1;
                GAME_WORDS->flags118 |= 0x10;
            } else {
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0xFF, 0.0f, 0.0f, 40.0f, z - 300.0f, 0x1000202, 0, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0xFF, 0.0f, 0.0f, 40.0f, z - 150.0f, 0x1000202, 0, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0xFF, 0.0f, 0.0f, 40.0f, z + 150.0f, 0x1000202, 0, 0);
                fn_8009F3C4(-1, 0x6B707, 0x88, 0, 0xFF, 0.0f, 0.0f, 40.0f, z + 300.0f, 0x1000202, 0, 0);
                scene->done1A0 = 1;
            }
        }
        if ((lbl_803381B0->flagsA70 & 0x8000) && scene->done1A2 == 0) {
            o = fn_8009F3C4(-1, 0x6B707, 0x24, 0, 0xFF, 0.0f, 0.0f, 0.0f, 21000.0f, 0x100201, 0xFF, 0);
            if (o != NULL) {
                o->state91 = 2;
                o->offset268.z = 0.0f;
                scene->done1A2 = 1;
            }
        }
    }
}
