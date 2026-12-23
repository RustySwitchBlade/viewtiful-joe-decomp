#include "game.h"

typedef struct Actor {
    u8 pad00[0x6C];
    GameVec3 rotation6C;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 state90;
    u8 pad91[0xA2 - 0x91];
    s16 kindA2;
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x190 - 0xAC];
    GameVec3 rotation190;
    u8 pad19C[0x1A8 - 0x19C];
    GameVec3 rotation1A8;
} Actor;

/* An object fn_800F47C8 returns; same head as an actor. rotation74, rotation198 and rotation1B0 are the z parts of the vectors at 0x6C, 0x190 and 0x1A8. */
typedef struct Effect {
    u8 pad00[0x74];
    f32 rotation74;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0xA4 - 0x90];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x198 - 0xAC];
    f32 rotation198;
    u8 pad19C[0x1B0 - 0x19C];
    f32 rotation1B0;
    u8 pad1B4[0x250 - 0x1B4];
    u8 link250[0x27];
    u8 byte277;
} Effect;

typedef struct GameFlags {
    u8 pad000[0x124];
    u32 flags124;
    u32 flags128;
    u8 pad12C[0x144 - 0x12C];
    s32 flags144;
    u8 pad148[0x57C - 0x148];
    u8 mode57C;
    u8 pad57D[0xA90 - 0x57D];
    u32 flagsA90;
} GameFlags;

#define GAME ((GameFlags *)lbl_803381B0)

Effect *fn_800F47C8(s32,s32,s32,s32,s32,f32,f32,f32,f32,s32,s32);
Actor *fn_8009F3C4(s32,s32,s32,s32,s32,f32,f32,f32,f32,s32,s32,s32);
s32 fn_800EA618(void *, void *, s32);
Actor *fn_8011C894(s32);
void fn_8018D764(s32, f32);
s32 fn_8018E4FC(s32, s32);

void fn_8015AEB8(Actor *e) {
    f32 step = lbl_803381B0->value52484;
    Actor *obj;
    Actor *gate;
    Effect *fx;
    f32 z;

    switch (e->state90) {
    case 0:
        if (GAME->flags124 & 8) {
            GAME->flags144 |= 0x80000000;
            GAME->mode57C = 0;
        }
        if (GAME->flags124 & 0x40) {
            GAME->flags144 |= 0x40000000;
            GAME->mode57C = 1;
        }
        fx = fn_800F47C8(-1, 0x40047, 0x5C, 0, 0xFF, 0.0f, 748.0f, -110.0f, 10202.0f, 0x1000202, 0);
        if (fx != NULL) {
            fx->rotation74 = fx->rotation198 = fx->rotation1B0 = 1.5707964f;
        }
        fx = fn_800F47C8(-1, 0x40007, 0xD1, 2, 0xFF, 0.0f, 0.0f, 0.0f, 4480.0f, 0x202, 0);
        if (fx != NULL) {
            fx->valueA4 = 500.0f;
            fx->valueA8 = 800.0f;
        }
        if (!(GAME->flags124 & 8)) {
            GAME->flags124 &= ~7;
        }
        if (GAME->flags124 & 4) {
            GAME->flagsA90 |= 0x10000000;
        }
        if (GAME->flags124 & 2) {
            GAME->flagsA90 |= 0x08000000;
        }
        if (GAME->flags124 & 1) {
            GAME->flagsA90 |= 0x04000000;
        }
        if (!(GAME->flags124 & 4)) {
            obj = fn_8009F3C4(-1, 0x10160007, 0xB6, 3, 0xFF, 0.0f, 100.0f, 116.0f, 7536.0f, 0x1000202, 0xFF, 0);
            if (obj != NULL) {
                obj->kindA2 = 3;
                obj->rotation6C.x = obj->rotation190.x = obj->rotation1A8.x = 3.1415927f;
            }
            fx = fn_800F47C8(-1, 7, 0x16, 0, 0xFF, 0.0f, -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (fx != NULL) {
                fn_800EA618(fx->link250, obj, -1);
                fx->byte277 = 0x80;
                fx->flags8C |= 0x10;
            }
        }
        if (!(GAME->flags124 & 2)) {
            obj = fn_8009F3C4(-1, 0x10160007, 0xB6, 2, 0xFF, 0.0f, 100.0f, -325.0f, 6455.0f, 0x1000202, 0xFF, 0);
            if (obj != NULL) {
                obj->kindA2 = 4;
            }
            fx = fn_800F47C8(-1, 7, 0x16, 0, 0xFF, 0.0f, -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (fx != NULL) {
                fn_800EA618(fx->link250, obj, -1);
                fx->byte277 = 0x80;
                fx->flags8C |= 0x10;
            }
        }
        if (!(GAME->flags124 & 1)) {
            obj = fn_8009F3C4(-1, 0x10160007, 0xB6, 2, 0xFF, 0.0f, 100.0f, -325.0f, 9051.0f, 0x1000202, 0xFF, 0);
            if (obj != NULL) {
                obj->kindA2 = 5;
            }
            fx = fn_800F47C8(-1, 7, 0x16, 0, 0xFF, 0.0f, -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (fx != NULL) {
                fn_800EA618(fx->link250, obj, -1);
                fx->byte277 = 0x80;
                fx->flags8C |= 0x10;
            }
        }
        z = (GAME->flags124 & 0x40) ? 11785.0f : 12900.0f;
        fn_8009F3C4(-1, 0x10140007, 0x5D, 3, 0xFF, 0.0f, 0.0f, 1700.0f, 12900.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5D, 2, 0xFF, 0.0f, 0.0f, 1100.0f, 12900.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5D, 1, 0xFF, 0.0f, 0.0f, 500.0f, 12900.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5D, 0, 0xFF, 0.0f, 0.0f, -100.0f, z, 0x202, 0xFF, 0);
        fx = fn_800F47C8(-1, 0x40007, 0x5C, 2, 0xFF, 0.0f, 0.0f, 2450.0f, 16815.0f, 0x1000202, 0);
        if (fx != NULL) {
            fx->rotation74 = fx->rotation198 = fx->rotation1B0 = 3.1415927f;
        }
        e->valueA4 = 0.0f;
        e->state90++;
        break;
    case 1:
        fn_8018E4FC(2, 1);
        if (GAME->flags144 & 0x80000000) {
            GAME->flags124 |= 8;
        }
        if (GAME->flagsA90 & 0x10000000) {
            GAME->flags124 |= 4;
        }
        if (GAME->flagsA90 & 0x08000000) {
            GAME->flags124 |= 2;
        }
        if (GAME->flagsA90 & 0x04000000) {
            GAME->flags124 |= 1;
        }
        gate = fn_8011C894(0x106);
        gate->flags8C &= ~4;
        gate = fn_8011C894(0x105);
        gate->flags8C &= ~4;
        gate = fn_8011C894(0x107);
        gate->flags8C &= ~4;
        e->valueA4 += step;
        if (e->valueA4 >= 30.0f) {
            if (!(GAME->flags128 & 0x20000000)) {
                gate = fn_8011C894(0x105);
                gate->flags8C |= 4;
            } else {
                gate = fn_8011C894(0x106);
                gate->flags8C |= 4;
            }
            gate = fn_8011C894(0x107);
            gate->flags8C |= 4;
            if (e->valueA4 >= 60.0f) {
                e->valueA4 = 0.0f;
            }
        }
        fn_8018D764(5, 900.0f);
        break;
    }
}
