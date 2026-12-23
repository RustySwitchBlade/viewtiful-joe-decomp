#include "game.h"

/* The controller object this function steps; only the fields it touches are named. */
typedef struct Scene {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timerA4;
    u8 padA8[0x198 - 0xA8];
    s32 value198;
} Scene;

/* Fields of Game used here; game.h names valueC8C modeC8C, some floats of the three vectors, and 0x1DCC sub. */
typedef struct GameWords {
    u8 pad0[0x158];
    u8 value158;
    u8 value159;
    u8 pad15A[0xC8C - 0x15A];
    u8 valueC8C;
    u8 valueC8D;
    u8 padC8E[0xC97 - 0xC8E];
    u8 valueC97;
    u8 padC98[0x1BA4 - 0xC98];
    GameVec3 atOff;
    GameVec3 eyeOff;
    GameVec3 rotOff;
    u8 pad1BC8[0x1DCC - 0x1BC8];
    GameEntity *entity1DCC;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* An entity with the word at 0x804 that game_entity.h does not name. */
typedef struct EntityView {
    u8 pad0[0x804];
    s32 value804;
} EntityView;

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
GameEntity *fn_800F49B4(s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);
s32 fn_8012A0C4(s32, s32);
void fn_8012A0E4(s32, s32);
s32 fn_8012A200(s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8018A344(s32, s32);

/* Steps state91 from 0 to 5. The player's height ends states 1 and 3, fn_8012A4B0 state 2 and timerA4 state 4.
   State 5 waits for fn_800E2A20, then sets the work-area bytes 0xC97, 0x158 and 0x159. */
void fn_80153A54(Scene *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity;

    switch (e->state91) {
    case 0:
        if (fn_8012A200(0) != 0) {
            fn_8012A0E4(0, 0);
            e->state91++;
        }
        /* fall through */
    case 1:
        fn_800050EC(0, 1, 0);
        if (fn_8012A0C4(1, 2) == 0) {
            fn_80129D10(1, 2);
        }
        entity = fn_800F49B4(0x61);
        if (entity != NULL) {
            entity->position184 = player->position184;
            ((EntityView *)entity)->value804 = 1;
        }
        lbl_803381B0->flagsA78 |= 0x40000000;
        GAME_WORDS->entity1DCC = &lbl_802C6280;
        if (lbl_803381B0->flagsAA4 & 0x01000000) {
            GAME_WORDS->atOff.x = 0.0f;
            GAME_WORDS->atOff.y = 0.0f;
            GAME_WORDS->atOff.z = 0.0f;
            GAME_WORDS->eyeOff.x = 0.0f;
            GAME_WORDS->eyeOff.y = 0.0f;
            GAME_WORDS->eyeOff.z = 0.0f;
            GAME_WORDS->rotOff.x = 0.0f;
            GAME_WORDS->rotOff.y = 0.0f;
            GAME_WORDS->rotOff.z = 0.0f;
        } else {
            GAME_WORDS->atOff.y = -200.0f;
            GAME_WORDS->eyeOff.y = -200.0f;
            GAME_WORDS->rotOff.x = -0.4f;
            GAME_WORDS->rotOff.y = 0.0f;
            GAME_WORDS->rotOff.z = 0.0f;
        }
        if (player->position184.y < -12500.0f) {
            e->state91++;
        }
        break;
    case 2:
        fn_8012A478();
        if (fn_8012A4B0() == 0) {
            return;
        }
        fn_8012A368(0x15);
        player->angle194 = 0.0f;
        fn_8018A344(1, 0);
        fn_800F93A4(player, 5, 0, 0, 5);
        fn_800E2A5C(e->value198);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(32.0f, -13470.0f, 11006.0f, -0.51f, 4.92f, 830.0f);
        player->flags7A8 |= 0x20;
        e->timerA4 = 0.0f;
        e->state91++;
        break;
    case 3:
        e->timerA4 += 1.0f;
        if (e->timerA4 > 30.0f) {
            player->flags7A8 &= ~0x20;
            player->position184.z = 13000.0f;
        }
        if (player->position184.y < -13700.0f) {
            e->timerA4 = 0.0f;
            e->state91++;
        }
        break;
    case 4:
        e->timerA4 += 1.0f;
        if (e->timerA4 > 60.0f) {
            e->value198 = fn_800E28FC(0x04000000, 0, 0xFF, 0x3C, 0);
            e->state91++;
        }
        break;
    case 5:
        if (fn_800E2A20(e->value198) != 0) {
            GAME_WORDS->valueC97 = 1;
            GAME_WORDS->value159 = GAME_WORDS->valueC8D + 1;
            GAME_WORDS->value158 = GAME_WORDS->valueC8C;
        }
        break;
    }
    player->referenceY -= 200.0f;
}

/* Constants no code refers to, between this function's pool and fn_80153DAC's; probably the
   pool of a function the original linker stripped. */
const f32 lbl_80209210[10] __attribute__((section(".rodata"))) = {
    0.0f, -50.0f, 3.0f, 0.01f, 0.3f, 0.1f, 10.0f, 4.5f, -20.0f, -0.03f,
};
