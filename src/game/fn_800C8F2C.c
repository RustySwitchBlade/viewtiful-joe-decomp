#include "game.h"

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
    u8 pad0[0xA4];
    u8 stateA4;
    u8 padA5[0xD0 - 0xA5];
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
    u8 pad100[0x222 - 0x100];
    u16 id222;
} Effect;

/* The fields of the game's work area read here; Game has no name for them. */
typedef struct EffectGame {
    u8 pad0[0x4C308];
    Sheet *sheets[0x500];
    u16 slots[0x500];
} EffectGame;

#define GAME ((EffectGame *)lbl_803381B0)

/* Takes the effect's sizes and offsets from its sheet, picks the cell for frameD7 and sets state 1. */
void fn_800C8F2C(Effect *effect)
{
    Sheet *sheet = GAME->sheets[GAME->slots[effect->id222]];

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
    effect->valueE0 = (u8)(effect->frameD7 % effect->columnsD6) * effect->valueEC;
    effect->valueE4 = (effect->frameD7 / effect->columnsD6) * effect->valueF0;
    effect->stateA4 = 1;
}
