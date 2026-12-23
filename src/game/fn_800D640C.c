/* Fills in the block at Game+0xC20: a rank from 0 to 4 for each of three measures, their rounded
   average, a flag for three zero ranks, and two values looked up by average rank and by mode. Then it
   appends the average rank to the list at Game+0x780. */
#include "game.h"

/* The block at Game+0xC20 (cleared by fn_800D62E0). */
typedef struct {
    s32 elapsed0;
    u32 value4; /* count2C / 60 */
    s32 count8;
    u8 padC[0x10 - 0xC];
    u8 rank10;
    u8 rank11;
    u8 rank12;
    u8 rank13;
    u8 flag14;
    u8 value15;
    u8 value16;
    u8 pad17[0x1A - 0x17];
    s16 value1A;
    s16 value1C;
    s16 limit1E;
    s16 limit20;
    u8 pad22[0x24 - 0x22];
    u32 start24;
    u8 pad28[0x2C - 0x28];
    u32 count2C;
} Work;

/* The block at Game+0x780: a list of ranks and one bit per entry. */
typedef struct {
    u8 pad0[0x56];
    u8 ranks56[0x78 - 0x56];
    u32 bits78[1];
    s8 count7C;
} Block;

/* Game, with the fields used here. */
typedef struct {
    u8 pad0[0xF8];
    u32 valueF8;
    u8 padFC[0x780 - 0xFC];
    Block block780;
    u8 pad800[0x804 - 0x800];
    s16 table804[18][16];
    u8 padA44[0xAF4 - 0xA44];
    s8 valueAF4;
    u8 padAF5[0xC20 - 0xAF5];
    Work workC20;
    u8 padC50[0xC8C - 0xC50];
    s8 modeC8C;
    s8 modeC8D;
} GameView;

#define GAME ((GameView *)lbl_803381B0)

extern s32 lbl_802212A4[][5]; /* by mode and average rank */
extern s32 lbl_8022136C[];    /* by mode */

void fn_800D7464(void);

void fn_800D640C(void) {
    GameView *game = GAME;
    Work *work = &game->workC20;
    Block *block = &game->block780;
    f32 percent;
    f32 sum;
    f32 average;
    s16 excess;
    s32 rank;

    fn_800D7464();
    work->elapsed0 = GAME->valueF8 - work->start24;
    percent = work->elapsed0 * 100 / work->limit1E;
    if (percent >= 100.0f) {
        work->rank10 = 0;
    } else if (percent >= 80.0f) {
        work->rank10 = 1;
    } else if (percent >= 60.0f) {
        work->rank10 = 2;
    } else if (percent >= 40.0f) {
        work->rank10 = 3;
    } else {
        work->rank10 = 4;
    }
    if (work->count8 <= 0) {
        work->rank12 = 0;
    } else if (work->count8 <= 2) {
        work->rank12 = 1;
    } else if (work->count8 <= 5) {
        work->rank12 = 2;
    } else if (work->count8 <= 10) {
        work->rank12 = 3;
    } else {
        work->rank12 = 4;
    }
    work->rank12 += GAME->table804[GAME->modeC8D][GAME->valueAF4];
    if (work->rank12 > 3) {
        work->rank12 = 4;
    }
    work->value4 = work->count2C / 60;
    excess = work->value4 - work->limit20;
    if (excess < 0) {
        excess = 0;
    }
    percent = excess * 100 / work->limit20;
    if (percent <= 0.0f) {
        work->rank11 = 0;
    } else if (percent <= 20.0f) {
        work->rank11 = 1;
    } else if (percent <= 40.0f) {
        work->rank11 = 2;
    } else if (percent <= 60.0f) {
        work->rank11 = 3;
    } else {
        work->rank11 = 4;
    }
    sum = work->rank10 + work->rank11 + work->rank12;
    average = sum / 3.0f;
    rank = average;
    if (average - rank >= 0.5) {
        rank++;
    }
    work->rank13 = rank;
    if (sum <= 1.1920929e-07f) {
        block->bits78[block->count7C >> 5] |= 0x80000000 >> (block->count7C & 31);
        work->flag14 = 1;
    } else {
        work->flag14 = 0;
    }
    work->value1A = lbl_802212A4[GAME->modeC8C][work->rank13];
    if (work->rank12 == 0 && work->value16 == 0) {
        work->value1C = lbl_8022136C[GAME->modeC8C];
    } else {
        work->value1C = 0;
    }
    block->ranks56[block->count7C] = work->rank13;
    block->count7C++;
}
