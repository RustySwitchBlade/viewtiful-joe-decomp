#include "game.h"

/* A 0x1270-byte entry of the array at Game+4. */
typedef struct ListEntity {
    GameTransform transform;
    u8 pad78[0x94 - 0x78];
    u8 id94;
    u8 pad95[0x184 - 0x95];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0xA14 - 0x19C];
    u32 flagsA14;
    u8 padA18[0x1270 - 0xA18];
} ListEntity;

/* Game fields used here; game.h names only flagsA90 of them. */
typedef struct GameView {
    u8 pad0[0x4];
    ListEntity *entities;
    u8 pad8[0x38 - 0x8];
    s32 entityCount;
    u8 pad3C[0x128 - 0x3C];
    u32 flags128;
    u8 pad12C[0xA90 - 0x12C];
    u32 flagsA90;
    u8 padA94[0x1DD4 - 0xA94];
    s32 object1DD4;
    u8 pad1DD8[0x1DFC - 0x1DD8];
    f32 matrix1DFC[3][4];
    s32 value1E2C;
    s32 value1E30;
} GameView;

typedef struct StageControl {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xA8 - 0x91];
    f32 angleA8;
} StageControl;

#define G ((GameView *)lbl_803381B0)

void fn_800D75D4(s32);
s32 fn_80129D10(s32, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void PSMTXRotRad(f32 (*)[4], char, f32);
s32 fn_800DF83C(s32, s32, s32);
void fn_8019CE70(s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_8018A744(void *, s32);

/*
 * State 0 waits for flag 0x80000000 in flagsA90 (its NULL check lets a missing id94 0x51 entry through, as the
 * search then stops at the array's end), then places the player and
 * starts angleA8 at pi or 0 by flag 0x40000000 in flags128. State 1 turns the entry's two z rotations and takes
 * angleA8 down to 0 or up to pi, setting matrix1DFC from it. State 2 replaces object1DD4, places the player again,
 * inverts flag 0x40000000, clears flag 0x80000000 and returns to state 0.
 */
void fn_8015D1C0(StageControl *control) {
    GameEntity *player = &lbl_802C6280;
    ListEntity *entity;
    ListEntity *end;

    entity = G->entities;
    end = entity + G->entityCount;
    for (; entity < end; entity++) {
        if (entity->id94 == 0x51) {
            break;
        }
    }

    switch (control->state90) {
    case 0:
        if (entity != NULL && (G->flagsA90 & 0x80000000)) {
            entity->flagsA14 &= ~0x00400000;
            fn_800D75D4(13);
            fn_80129D10(1, 7);
            fn_8018A344(1, 3);
            fn_8009FEC0(0x51, 3, 6);
            fn_8009FEC0(0x6B, 4, 6);
            fn_80004FF8(0.0f, 0.0f, -750.0f, 0.1483529955148697f, -0.7853981852531433f, 540.0f);
            fn_800050EC(0, 0, 0);
            player->flags7A8 |= 0x20;
            player->position184.y = -60.0f;
            player->position184.z = 3350.0f;
            fn_800F93A4(player, 5, 0, 0, 0);
            if (G->flags128 & 0x40000000) {
                control->angleA8 = 3.1415927f;
            } else {
                control->angleA8 = 0.0f;
            }
            control->state90++;
        }
        break;
    case 1:
        if (G->flags128 & 0x40000000) {
            control->angleA8 -= 0.01745329238474369f;
            entity->transform.rotation.z -= 0.03490658476948738f;
            entity->rotation190.z -= 0.03490658476948738f;
            if (control->angleA8 <= 0.0f) {
                control->angleA8 = 0.0f;
                control->state90++;
            }
        } else {
            control->angleA8 += 0.01745329238474369f;
            entity->transform.rotation.z += 0.03490658476948738f;
            entity->rotation190.z += 0.03490658476948738f;
            if (control->angleA8 >= 3.1415927f) {
                control->angleA8 = 3.1415927f;
                control->state90++;
            }
        }
        PSMTXRotRad(G->matrix1DFC, 'z', control->angleA8);
        break;
    case 2:
        if (G->flags128 & 0x40000000) {
            fn_8019CE70(G->object1DD4);
            G->object1DD4 = fn_800DF83C(G->value1E2C, 0, -2);
            PSMTXRotRad(G->matrix1DFC, 'z', 0.0f);
            player->position184.z = 3350.0f;
            player->position184.y = -141.0f;
            player->referenceY = -141.0f;
        } else {
            fn_8019CE70(G->object1DD4);
            G->object1DD4 = fn_800DF83C(G->value1E30, 0, -2);
            PSMTXRotRad(G->matrix1DFC, 'z', 3.1415927f);
            player->position184.z = 3340.0f;
            player->position184.y = -461.0f;
            player->referenceY = -461.0f;
        }
        fn_800067D0(player->group794, player->flags8C & 0x80000, &player->position184, (GameVec3 *)&player->value190,
                    NULL, &player->transform.position, NULL, 0);
        fn_800FE8C0(player, 1, 0);
        fn_80129D10(1, 8);
        fn_8018A744(control, 0);
        G->flags128 ^= 0x40000000;
        G->flagsA90 &= ~0x80000000;
        control->state90 = 0;
        break;
    }
}
