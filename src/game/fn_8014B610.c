#include "game.h"

/* The objects this function changes; only the fields touched here are named. */
typedef struct Part {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x184 - 0x6C];
    GameVec3 position184;
    u8 pad190[0x7AC - 0x190];
    GameVec3 position7AC;
} Part;

typedef struct Scene {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0xD8 - 0x93];
    Part *partD8;
    u8 padDC[0xE0 - 0xDC];
    Part *partE0;
    Part *partE4;
} Scene;

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
Part *fn_8009F8A4(s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8014B8EC(void *);
void fn_8019CF9C(void *);

/* Steps two sequences: state91 moves partD8, partE0 and partE4, state92 sets the player's motion.
   fn_8019CF9C is called once bits 0x30000000 of flagsA90 are both set. */
void fn_8014B610(Scene *e) {
    GameEntity *player = &lbl_802C6280;
    Part *part = e->partD8;

    switch (e->state91) {
    case 0:
        e->partD8 = fn_8009F8A4(0x92, 0);
        if (e->partD8) {
            e->state91++;
        }
        break;
    case 1:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(1244.0f, 1174.0f, 1255.0f, 0.64f, 4.71f, 440.0f);
        part->position7AC = part->position184;
        e->state91++;
        break;
    case 2:
        part->position184.y += 1.0f;
        if (part->position184.y > 1220.0f) {
            e->state91++;
            fn_80005378(2, 10, 10.0f);
        }
        break;
    case 3:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(1137.0f, 794.0f, 585.0f, -0.27f, 3.8f, 540.0f);
        fn_80005378(2, 120, 10.0f);
        e->state91++;
        break;
    case 4:
        e->partE0->position60.y -= 4.0f;
        e->partE4->position60.y -= 4.0f;
        if (e->partE0->position60.y < 0.0f) {
            e->partE0->position60.y = 0.0f;
            e->partE4->position60.y = 0.0f;
            e->state91++;
        }
        break;
    case 5:
        e->state91 = 6;
        break;
    case 6:
        fn_800FE8C0(e, 2, 0);
        break;
    }

    switch (e->state92) {
    case 0:
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 0, 10);
        } else {
            fn_800F93A4(player, 0, 0, 1, 15);
        }
        e->state92++;
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y) {
            fn_800F93A4(player, 0, 0, 0, 10);
            e->state92++;
        }
        break;
    }

    fn_8014B8EC(e->partE0);
    fn_8014B8EC(e->partE4);
    if ((lbl_803381B0->flagsA90 & 0x30000000) == 0x30000000) {
        fn_8019CF9C(e);
    }
}
