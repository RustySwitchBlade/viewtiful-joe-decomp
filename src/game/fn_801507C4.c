#include "game.h"
#include "game_entity.h"

/* Game work-area fields used here that game.h does not name. */
typedef struct GameView80150A70 {
    u8 pad0[0x158];
    u8 value158;
    u8 value159;
    u8 pad15A[0x160 - 0x15A];
    s8 value160;
    u8 pad161[0xA74 - 0x161];
    u32 flagsA74;
    u8 padA78[0xC97 - 0xA78];
    u8 valueC97;
    u8 padC98[0x1AF8 - 0xC98];
    f32 cameraTargetY1AF8;
} GameView80150A70;

#define GAME_VIEW ((GameView80150A70 *)lbl_803381B0)

/* The state object these handlers run on. */
typedef struct Script80150A70 {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 count9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 valueA4;
    u8 padA8[0xD8 - 0xA8];
    GameEntity *entityD8;
    u8 padDC[0x198 - 0xDC];
    s32 value198;
    u8 pad19C[0x1A0 - 0x19C];
    s16 value1A0;
} Script80150A70;

f64 fn_801B5398(f64);
void fn_8018B2E8(s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80192DA8(GameEntity *, s32);
s32 fn_80005378(s32, s32, f32);
void *fn_800F49B4(s32);
void fn_8019C7CC(void *);
void *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_801513AC(void *);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_801511D0(f32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
void *fn_8009F844(s32);

/*
 * Two-step set-up for the sequence in fn_80150A70: once fn_8012A4B0 returns nonzero it places the
 * player, spawns entityD8, and sets kind90 to 1 and state91 back to 0.
 */
void fn_801507C4(Script80150A70 *script)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *other;

    switch (script->state91) {
    case 0:
        GAME_VIEW->valueC97 = 0;
        fn_8012A478();
        script->state91++;
        break;
    case 1:
        if (fn_8012A4B0() != 0) {
            fn_8012A368(0x1D);
            fn_8018A344(1, 3);
            fn_8009FEC0(8, 4, 6);
            fn_8009FEC0(0x56, 3, 6);
            fn_8009FEC0(0xAA, 4, 6);
            fn_8009FEC0(0xAB, 4, 6);
            fn_8009FEC0(0xAC, 4, 6);
            fn_8009FEC0(0xAD, 4, 6);
            fn_8009FEC0(0xAE, 4, 6);
            fn_8009FEC0(0x2D, 4, 6);
            fn_8009FEC0(0x2E, 4, 6);
            fn_8009FEC0(1, 3, 2);
            fn_800A0094(0x295, 6);
            player->referenceY = player->position184.y = 9175.0f;
            player->position184.z = 3645.0f;
            player->angle194 = 3.1415927f;
            fn_800F93A4(player, 0x2C, 0, 0, 0);
            player->flags17C &= ~0x01800000;
            player->flags17C |= 0x00600000;
            player->flags17C &= ~0x00180000;
            other = fn_8009F844(1);
            if (other != NULL) {
                other->flags7A8 |= 0x80000000;
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1155.0f, 9310.0f, 1600.0f, 0.15f, 5.69f, 310.0f);
            script->entityD8 = fn_800F47C8(-1, 0x40047, 8, 0, 0xFF, 1.5707964f, -600.0f, 9400.0f, 3350.0f, 0x202, 0);
            if (script->entityD8 != NULL) {
                if (GAME_VIEW->value160 == 0) {
                    script->entityD8->flags17C &= ~0x40000000;
                } else if (GAME_VIEW->value160 == 6) {
                    script->entityD8->flags17C &= ~0x20000000;
                } else if (GAME_VIEW->value160 == 7) {
                    script->entityD8->flags17C &= ~0x08000000;
                } else if (GAME_VIEW->value160 == 8) {
                    script->entityD8->flags17C &= ~0x10000000;
                }
            }
            fn_8018B2E8(0x42D, 0x78);
            script->state91 = 0;
            script->kind90 = 1;
        }
        break;
    }
}

void fn_80150A6C(void)
{
}

/*
 * Nine-step sequence stepped by state91: moves the player and entityD8, spawns entities in
 * steps 6 and 7, and in step 8 calls fn_801511D0 and, once fn_800E2A20 returns nonzero for
 * value198, writes the work-area bytes 0xC97, 0x158 and 0x159.
 */
void fn_80150A70(Script80150A70 *script)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *other = script->entityD8;
    f32 delta = lbl_803381B0->value52484;
    f32 scale = 1.0f;
    void *spawned;
    s16 i;
    f64 y;

    switch (script->state91) {
    case 0:
        if (script->valueA4 < 180.0f) {
            script->valueA4 += 2.0f;
        } else {
            script->state91++;
        }
        y = other->position184.y;
        other->position184.y = y - fn_801B5398(script->valueA4 * 3.1415927f / 180.0f);
        other->position184.x += 6.6666665f;
        break;
    case 1:
        fn_8018B2E8(0x42E, 0x50);
        fn_800F93A4(player, 6, 0, 0, 10);
        player->value7EC = 18.0f;
        player->flags17C &= ~0x00C00000;
        player->flags17C |= 0x01200000;
        player->flags17C &= ~0x00180000;
        script->valueA4 = (player->position184.z - other->position184.z) / 90.0f;
        script->state91++;
        break;
    case 2:
        script->count9C++;
        GAME_VIEW->cameraTargetY1AF8 = player->transform.position.y;
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 0.2f;
        lbl_803381B0->value1C00 = 0.2f;
        player->position184.z -= script->valueA4;
        player->value7EC += delta * 1.4;
        if (player->value7EC < 0.0f && player->position184.y < other->position184.y) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1255.0f, 9420.0f, 1473.0f, -0.31f, 12.88f, 220.0f);
            GAME_VIEW->flagsA74 |= 0x20000000;
            if (GAME_VIEW->value160 == 0) {
                other->flags17C |= 0x40000000;
            } else if (GAME_VIEW->value160 == 6) {
                other->flags17C |= 0x20000000;
            } else if (GAME_VIEW->value160 == 7) {
                other->flags17C |= 0x08000000;
            } else if (GAME_VIEW->value160 == 8) {
                other->flags17C |= 0x10000000;
            }
            other->position184.x = other->transform.position.x = 0.0f;
            other->position184.y = other->transform.position.y = 0.0f;
            other->position184.z = other->transform.position.z = 0.0f;
            other->angle194 = other->transform.rotation.y = 0.0f;
            other->flags8C &= ~0x00040000;
            fn_80192DA8(other, 1);
            player->position184.x = 0.0f;
            player->position184.y = 9382.0f;
            player->position184.z = 3473.0f;
            player->value190 = -0.25f;
            player->angle194 = 1.5707964f;
            player->flags7A8 &= ~1;
            script->state91++;
        }
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1255.0f, 9480.0f, 1473.0f, 0.18f, 11.03f, 390.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 1.5f;
        lbl_803381B0->value1C00 = 1.5f;
        script->count9C = 0;
        lbl_803381B0->flagsA98 |= 0x100;
        script->state91++;
        break;
    case 4:
        script->count9C++;
        if (script->count9C > 0x3C) {
            script->valueA4 = 20.0f;
            fn_80005378(2, 0xF, 20.0f);
            script->state91++;
        }
        break;
    case 5:
        player->position184.x += script->valueA4;
        player->position184.y += 5.0f;
        if (player->position184.x > 830.0f) {
            script->state91++;
        }
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1997.0f, 9700.0f, 1478.0f, 0.25f, 4.75f, 620.0f);
        break;
    case 6:
        fn_80005378(2, 0x1E, 20.0f);
        spawned = fn_800F49B4(0x2D);
        if (spawned != NULL) {
            fn_8019C7CC(spawned);
            fn_800F47C8(-1, 0x40047, 0x2E, 0, 0xFF, 0.0f, 922.0f, 9195.0f, 3479.0f, 0x202, 0);
            script->state91++;
        }
        break;
    case 7:
        for (i = 0; i < 7; i++) {
            spawned = fn_800F47C8(-1, 0x40047, 0xAA, 0, 0xFF, 1.5707964f, 920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawned != NULL) {
                fn_801513AC(spawned);
            }
            spawned = fn_800F47C8(-1, 0x40047, 0xAB, 0, 0xFF, 1.5707964f, 920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawned != NULL) {
                fn_801513AC(spawned);
            }
            spawned = fn_800F47C8(-1, 0x40047, 0xAC, 0, 0xFF, 1.5707964f, 920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawned != NULL) {
                fn_801513AC(spawned);
            }
            spawned = fn_800F47C8(-1, 0x40047, 0xAD, 0, 0xFF, 1.5707964f, 920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawned != NULL) {
                fn_801513AC(spawned);
            }
            spawned = fn_800F47C8(-1, 0x40047, 0xAE, 0, 0xFF, 1.5707964f, 920.0f, 9500.0f, 3480.0f, 0x202, 0);
            if (spawned != NULL) {
                fn_801513AC(spawned);
            }
        }
        script->state91++;
        script->valueA4 = 60.0f;
        lbl_803381B0->flagsA98 |= 0x80000100;
        break;
    case 8:
        script->valueA4 -= scale;
        if (script->valueA4 < 0.0f) {
            lbl_803381B0->flagsA98 &= ~0x80000000;
            lbl_803381B0->flagsA98 &= ~0x100;
            if (script->value1A0 == 0) {
                script->value198 = fn_800E28FC(0x04000000, 0, -1, 0x1E, 0);
                script->value1A0 = 1;
            }
        } else {
            scale = 0.33f;
        }
        player->position184.x += scale * 10.0f;
        other->position184.y += scale * 5.0f;
        fn_801511D0(scale);
        if (script->value1A0 == 1) {
            if (fn_800E2A20(script->value198) != 0) {
                GAME_VIEW->valueC97 = 1;
                GAME_VIEW->value158 = 2;
                GAME_VIEW->value159 = 0;
            }
        }
        break;
    }
}
