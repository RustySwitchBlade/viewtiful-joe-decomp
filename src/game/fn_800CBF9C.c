#include "game.h"

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    u8 pad0[0x1C];
    f32 value1C;
    u8 pad20[0x2C - 0x20];
    s16 index2C;
    u8 pad2E[0x30 - 0x2E];
    f32 value30;
} EffectState;

/* What the game's table at 0x4C308 points to. */
typedef struct Sheet {
    u16 width;
    u16 height;
    s16 x;
    s16 y;
    u16 value8;
    u8 valueA;
    u8 flagsB;
} Sheet;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0xA4 - 0x4C];
    u8 stateA4;
    u8 stateA5;
    u8 padA6[0xD0 - 0xA6];
    u32 flagsD0;
    u8 padD4[0xD6 - 0xD4];
    u8 columnsD6;
    u8 frameD7;
    s32 valueD8;
    Sheet *sheetDC;
    f32 valueE0;
    f32 valueE4;
    u8 padE8[0xEC - 0xE8];
    f32 valueEC;
    f32 valueF0;
    u8 padF4[0xF8 - 0xF4];
    f32 valueF8;
    f32 valueFC;
    u8 pad100[0x114 - 0x100];
    EffectState state;
    u8 pad148[0x222 - 0x148];
    u16 id222;
    u8 pad224[0x22C - 0x224];
    u32 flags22C;
} Effect;

/* Records of the table at offset 0x30 of the game's work area. */
typedef struct Record {
    u8 pad0[0x95];
    u8 state95;
    u8 pad96[0xB6 - 0x96];
    s16 valueB6;
    u8 padB8[0x120 - 0xB8];
} Record;

/* The fields of the game's work area read here; Game has no name for them. */
typedef struct EffectGame {
    u8 pad0[0x30];
    Record *records30;
    u8 pad34[0x4C308 - 0x34];
    Sheet *sheets[0x500];
    u16 slots[0x500];
} EffectGame;

/* The one field of lbl_802C6280 read here; GameEntity has no name for it. */
typedef struct PlayerWork {
    u8 pad0[0x28AC];
    s16 value28AC;
} PlayerWork;

#define GAME ((EffectGame *)lbl_803381B0)

/* Takes the effect's sizes and offsets from its sheet and picks the cell for frameD7. */
void fn_800CBF9C(Effect *effect)
{
    EffectState *state = &effect->state;
    Record *record = &GAME->records30[state->index2C];
    PlayerWork *player = (PlayerWork *)&lbl_802C6280;
    Sheet *sheet;

    sheet = GAME->sheets[GAME->slots[effect->id222]];
    effect->sheetDC = sheet;
    effect->valueEC = sheet->width;
    effect->valueF0 = sheet->height;
    effect->valueF8 = sheet->x;
    effect->valueFC = sheet->y;
    effect->valueD8 = sheet->value8;
    effect->columnsD6 = 0x400 / sheet->width;
    effect->flagsD0 |= sheet->flagsB << 8;
    if (sheet->x == 0 && sheet->y == 0) {
        effect->valueF8 = effect->valueEC * 0.5f;
        effect->valueFC = effect->valueF0 * 0.5f;
    }
    {
        u8 column = effect->frameD7 % effect->columnsD6;
        u8 row = effect->frameD7 / effect->columnsD6;

        effect->valueE0 = column * effect->valueEC;
        effect->valueE4 = row * effect->valueF0;
    }
    effect->flags22C |= 0x40000;
    if (record->state95 == 1) {
        effect->flagsD0 |= 0x1000;
    }
    state->value30 = record->valueB6 * 48.0f;
    if (effect->stateA5 == 5) {
        effect->position.y = state->value1C - player->value28AC;
    }
    effect->stateA4 = 1;
}
