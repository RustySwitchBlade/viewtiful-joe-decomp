#include "game.h"

/* The controller object this function steps; only the field it touches is named. */
typedef struct Scene {
    u8 pad0[0xA4];
    f32 stepA4;
} Scene;

/* One record of the array at Game+0xC. */
typedef struct Record7C8 {
    u8 pad0[0xA4];
    f32 offsetA4;
    u8 padA8[0x178 - 0xA8];
    u32 flags178;
    u8 pad17C[0x27C - 0x17C];
    f32 matrix27C[3][4];
    u8 pad2AC[0x7B8 - 0x2AC];
    u16 id7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Record7C8;

/* Fields of Game this function uses, by offset; game.h names only modeC8C of them. */
typedef struct GameWords {
    u8 pad0[0xC];
    Record7C8 *recordsC;
    u8 pad10[0x40 - 0x10];
    s32 recordCount40;
    u8 pad44[0x120 - 0x44];
    u32 flags120;
    u8 pad124[0xC8C - 0x124];
    u8 modeC8C;
    u8 areaC8D;
    u8 padC8E[0x1AF4 - 0xC8E];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
    u8 pad1B28[0x1C58 - 0x1B28];
    f32 value1C58;
    f32 value1C5C;
    f32 value1C60;
    f32 value1C64;
    u8 pad1C68[0x1CB8 - 0x1C68];
    f32 blend1CB8;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_801517DC(Record7C8 *, f32);

/* Passes 0.1 to 2 times stepA4 to fn_801517DC for the records with ids 0xD-0x17 and 0x3B-0x3D. Then, if
   modeC8C is 2, areaC8D is 0 and one bit each of flagsA70 and flags120 is clear, sets eight more words of Game,
   three of them from blend1CB8. */
void fn_8015158C(Scene *e) {
    Record7C8 *record;

    for (record = GAME_WORDS->recordsC; record < GAME_WORDS->recordsC + GAME_WORDS->recordCount40; record++) {
        if (record->id7B8 == 0xD) {
            fn_801517DC(record, e->stepA4);
        }
        if (record->id7B8 == 0xE) {
            fn_801517DC(record, e->stepA4 * 0.8f);
        }
        if (record->id7B8 == 0xF) {
            fn_801517DC(record, e->stepA4 * 0.5f);
        }
        if (record->id7B8 == 0x10) {
            fn_801517DC(record, e->stepA4 * 0.3f);
        }
        if (record->id7B8 == 0x11) {
            fn_801517DC(record, e->stepA4 * 0.2f);
        }
        if (record->id7B8 >= 0x12 && record->id7B8 <= 0x17) {
            fn_801517DC(record, e->stepA4 * 0.1f);
        }
        if (record->id7B8 >= 0x3B && record->id7B8 <= 0x3D) {
            fn_801517DC(record, e->stepA4 * 2.0f);
        }
    }
    if (!(lbl_803381B0->flagsA70 & 0x08000000) && !(GAME_WORDS->flags120 & 0x40000000)
        && GAME_WORDS->modeC8C == 2 && GAME_WORDS->areaC8D == 0) {
        f32 blend = GAME_WORDS->blend1CB8;
        f32 rest = 1.0f - blend;

        GAME_WORDS->value1C58 = 1500.0f;
        GAME_WORDS->value1C5C = 950.0f;
        GAME_WORDS->value1C60 = 1580.0f;
        GAME_WORDS->value1C64 = 700.0f;
        GAME_WORDS->cameraTarget1AF4.y = rest * -100.0f + 200.0f + blend * 0.0f;
        GAME_WORDS->cameraPos1B00.y = rest * 125.0f + 200.0f + blend * 200.0f;
        GAME_WORDS->value1B24 = rest * 260.0f + 560.0f + blend * 260.0f;
        lbl_803381B0->flagsA78 |= 0x01100000;
    }
}
