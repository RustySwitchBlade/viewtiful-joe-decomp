#include "game.h"

/* The controller object this function steps; only the fields it touches are named. */
typedef struct Scene {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 stepA4;
    u8 padA8[0xB4 - 0xA8];
    GameVec3 positionB4;
    u8 padC0[0xD8 - 0xC0];
    void *partsD8[2];
} Scene;

/* The object fn_800C513C returns. */
typedef struct Effect {
    u8 pad0[0x5C];
    f32 value5C;
    u8 pad60[0x98 - 0x60];
    f32 value98;
} Effect;

/* Words of Game that game.h does not name. */
typedef struct GameWords {
    u8 pad0[0x1AF4];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Effect *fn_800C513C(s32, s32, GameVec3 *);
void fn_800E0744(s32);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
s32 fn_80188E78(void *, s32);
void fn_801894D8(s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
s32 fn_80192A6C(void);
void fn_8019C7CC(void *);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

/* Steps state91 from 0 to 7 (state 1 goes straight to 3), then advances state90 once state 7 has run its
   timer out. Does no step when fn_8018AC50 returns nonzero. */
void fn_8013AFE0(Scene *e) {
    GameEntity *player = &lbl_802C6280;
    GameVec3 pos = {0.0f, -1686.0f, 2500.0f};
    GameVec3 rot = {0.0f, 0.0f, 0.0f};

    if (fn_8018AC50(e, &pos, &rot)) {
        fn_800FE8C0(e, 3, 0);
        fn_801894D8(1);
        return;
    }
    switch (e->state91) {
    case 0:
        if (fn_80188E78(e, 0)) {
            e->state91++;
        }
        break;
    case 1:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(5600.0f, player->vector19C.y, 10943.0f, -0.08f, 5.2f, 510.0f);
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1BFC = 0.2f;
        lbl_803381B0->value1C00 = 0.2f;
        GAME_WORDS->cameraTarget1AF4 = player->vector19C;
        e->timer9C = 0;
        e->state91++;
        fn_800F93A4(player, 6, 0, 0, 5);
        player->value7EC = 25.0f;
        e->stepA4 = (player->position184.z - pos.z) / 130.0f;
        e->timer9C = 0;
        e->state91++;
        break;
    case 3:
        player->position184.z -= 9.0f;
        if (player->value7EC > 0.0f) {
            player->value7EC += 1.6f;
            GAME_WORDS->cameraTarget1AF4 = player->vector19C;
        }
        if (e->timer9C >= 50) {
            player->position184.z = 2730.0f;
            player->position184.y = -1400.0f;
            e->timer9C = 83;
            fn_8019C7CC(e->partsD8[0]);
            fn_8019C7CC(e->partsD8[1]);
            if (!fn_80192A6C()) {
                player->flags17C &= ~0x20000000;
                player->flags17C |= 0x50000000;
            }
            fn_800E0744(0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(3688.0f, -1606.0f, 11498.0f, -0.03f, 6.84f, 250.0f);
            e->state91++;
        }
        /* fall through */
    case 4:
        if (e->timer9C >= 50) {
            player->position184.z -= 8.0f;
        }
        e->timer9C++;
        if (player->position184.y == player->referenceY) {
            e->state91++;
        }
        break;
    case 5: {
        GameVec3 out;
        Effect *effect;
        s8 i;

        for (i = 0; i < 4; i++) {
            fn_800067D0(player->group794, player->flags8C & 0x80000, &player->transform.position, &player->transform.rotation, NULL, &out, NULL, 0);
            out.x += fn_8019D704() * 20.0f;
            out.z += fn_8019D704() * 20.0f;
            out.y += fn_8019D6A4() * 10.0f;
            effect = fn_800C513C(0x128, 1, &out);
            if (effect != NULL) {
                effect->value98 = 0.8f;
                effect->value5C = 1.0f;
            }
        }
        fn_800F93A4(player, 1, 0, 1, 5);
        e->timer9C = 0;
        e->state91++;
        break;
    }
    case 6:
        e->timer9C++;
        if (e->timer9C > 20) {
            fn_800F93A4(player, 0, 0, 1, 15);
            e->positionB4 = player->position184;
            e->positionB4.z += 200.0f;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(player->transform.position.x + 0.0f, player->transform.position.y + 200.0f, player->transform.position.z + 0.0f,
                        0.148353f, 4.712389f - player->transform.rotation.y, 560.0f);
            GAME_WORDS->cameraTarget1AF4.x += 110.0f;
            GAME_WORDS->cameraPos1B00.x += 209.99998f;
            lbl_803381B0->flagsA78 |= 0x08000000;
            lbl_803381B0->value1BFC = 0.2f;
            lbl_803381B0->value1C00 = 0.2f;
            e->timer9C = 0;
            e->state91++;
        }
        break;
    case 7:
        player->angle194 += fn_800E9358(&player->position184, &e->positionB4, player->angle194, 0.31415927f);
        e->timer9C++;
        if (e->timer9C > 15) {
            e->state90++;
        }
        break;
    }
}
