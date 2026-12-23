#include "game.h"

/* The controller object this function steps; only the fields it touches are named. */
typedef struct Scene {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 stepA4;
    u8 padA8[0xB4 - 0xA8];
    GameVec3 stepB4;
    u8 padC0[0x1A0 - 0xC0];
    s16 value1A0;
} Scene;

/* One record of the array at Game+0xC. */
typedef struct Record7C8 {
    u8 pad0[0x7B8];
    u16 id7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Record7C8;

/* Words of Game that game.h does not name. */
typedef struct GameWords {
    u8 pad0[0xC];
    Record7C8 *recordsC;
    u8 pad10[0x40 - 0x10];
    s32 recordCount40;
    u8 pad44[0x1AF4 - 0x44];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_80003480(void);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
void fn_80005108(s32, s32);
s32 fn_80005378(s32, s32, f32);
s32 fn_800D7A54(void *);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_80151F84(Record7C8 *, f32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);

/* Steps state91 from 0 to 5. State 5 passes 0.1 to 2 times stepA4 to fn_80151F84 for the records with ids
   0xD-0x17 and 0x3B-0x3D, and lowers stepA4 by 0.001 each time until it reaches 0.025. Does no step when
   fn_8018AC50 returns nonzero. */
void fn_80151A70(Scene *e) {
    GameEntity *player = &lbl_802C6280;
    Record7C8 *record;

    if (fn_8018AC50(e, NULL, NULL)) {
        fn_800FE8C0(e, 2, 0);
        e->value1A0 = 1;
        return;
    }
    switch (e->state91) {
    case 0:
        if (fn_800D7A54(e)) {
            e->state91++;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8(120.0f, 1258.0f, 939.0f, 0.32f, 5.03f, 480.0f);
        GAME_WORDS->cameraTarget1AF4 = player->transform.position;
        break;
    case 1:
        fn_8012A478();
        if (fn_8012A4B0()) {
            fn_8012A368(0x12);
            fn_80005378(2, 30, 20.0f);
            e->timer9C = 0;
            e->state91++;
        }
        break;
    case 2:
        GAME_WORDS->cameraTarget1AF4 = player->transform.position;
        player->position184.z += 30.0f;
        e->timer9C++;
        if (e->timer9C > 50) {
            lbl_803381B0->flagsA98 |= 0x80;
            e->timer9C = 0;
            e->stepB4.x = (0.0f - player->position184.x) / 30.0f;
            e->stepB4.y = (900.0f - player->position184.y) / 30.0f;
            e->stepB4.z = (6000.0f - player->position184.z) / 30.0f;
            e->state91++;
        }
        break;
    case 3:
        player->position184.x += e->stepB4.x;
        player->position184.y += e->stepB4.y;
        player->position184.z += e->stepB4.z;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(9.0f, 1000.0f, 4031.0f, -0.24f, 5.13f, 370.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 0.25f;
        lbl_803381B0->value1C00 = 0.25f;
        e->timer9C++;
        if (e->timer9C >= 30) {
            lbl_803381B0->flagsA98 &= ~0x80;
            e->timer9C = 0;
            e->state91++;
        }
        break;
    case 4:
        e->stepA4 = 0.1f;
        fn_80003480();
        fn_800050EC(0, 2, 1);
        fn_80005108(0, 1);
        e->state91++;
        /* fall through */
    case 5:
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 1.5f;
        lbl_803381B0->value1C00 = 1.5f;
        GAME_WORDS->cameraPos1B00.y = player->transform.position.y;
        lbl_803381B0->value1BA8 = 100.0f;
        if (GAME_WORDS->cameraPos1B00.y > 1500.0f) {
            GAME_WORDS->cameraPos1B00.y = 1500.0f;
        }
        if (GAME_WORDS->cameraPos1B00.y < 500.0f) {
            GAME_WORDS->cameraPos1B00.y = 500.0f;
        }
        GAME_WORDS->value1B24 = 800.0f;
        for (record = GAME_WORDS->recordsC; record < GAME_WORDS->recordsC + GAME_WORDS->recordCount40; record++) {
            if (record->id7B8 == 0xD) {
                fn_80151F84(record, e->stepA4);
            }
            if (record->id7B8 == 0xE) {
                fn_80151F84(record, e->stepA4 * 0.8f);
            }
            if (record->id7B8 == 0xF) {
                fn_80151F84(record, e->stepA4 * 0.5f);
            }
            if (record->id7B8 == 0x10) {
                fn_80151F84(record, e->stepA4 * 0.3f);
            }
            if (record->id7B8 == 0x11) {
                fn_80151F84(record, e->stepA4 * 0.2f);
            }
            if (record->id7B8 >= 0x12 && record->id7B8 <= 0x17) {
                fn_80151F84(record, e->stepA4 * 0.1f);
            }
            if (record->id7B8 >= 0x3B && record->id7B8 <= 0x3D) {
                fn_80151F84(record, e->stepA4 * 2.0f);
            }
        }
        e->stepA4 -= 0.001f;
        if (e->stepA4 <= 0.025f) {
            fn_800FE8C0(e, 2, 0);
        }
        break;
    }
}
