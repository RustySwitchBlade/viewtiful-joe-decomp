#include "game.h"

/* The entity fields this function touches (the script's object and the player). */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0x184 - 0x92];
    GameVec3 position184;
    u8 pad190[0x1F8 - 0x190];
    f32 value1F8;
    u8 pad1FC[0x2D4 - 0x1FC];
    f32 referenceY;
    u8 pad2D8[0x7EC - 0x2D8];
    f32 value7EC;
} Actor;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xE0];
    u16 valueE0;
    u8 padE2[0x114 - 0xE2];
    u32 flags114;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

#define PLAYER ((Actor *)&lbl_802C6280)

void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
s32 fn_800FE1AC(Actor *, s32);
void fn_8011A15C(void);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

/* The fn_8012ACB8 handler for kind90 == 2, in steps kept in state91: ends at once if bit 0x40000 of
   Game+0x114 is set; else places the player, moves it by 6 a frame until its y is at or below
   referenceY, then sets that bit and ends. */
void fn_8012AD74(Actor *e) {
    Actor *player = PLAYER;

    switch (e->state91) {
    case 0:
        if (GAME_WORDS->flags114 & 0x40000) {
            fn_8019CF9C(e);
            break;
        }
        fn_8018A344(1, 0);
        GAME_WORDS->valueE0 = 0;
        fn_800FE1AC(player, 0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(830.0f, 180.0f, 220.0f, 0.15f, 4.71f, 560.0f);
        lbl_803381B0->flagsA98 |= 0x8000;
        player->value1F8 = player->position184.z = 1800.0f;
        e->state91++;
        break;
    case 1:
        fn_800F93A4(player, 6, 0, 0, 0);
        player->value7EC = 16.0f;
        player->flags8C &= ~0x1000;
        e->state91++;
        break;
    case 2:
        player->position184.z += 6.0f;
        player->value7EC += 1.4f;
        if (player->position.y <= player->referenceY) {
            player->flags8C |= 0x1000;
            fn_8018A744(e, 1);
            fn_8019CF9C(e);
            fn_8011A15C();
            GAME_WORDS->flags114 |= 0x40000;
        }
        break;
    }
}
