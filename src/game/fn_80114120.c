/* The results tally (fn_80114120): averages the ranks fn_800D640C recorded, updates the medal
   grid, then shows the rank sprites and adds the stage's bonuses to Game+0xF8. */
#include "game.h"

/* The medal grid at Game+0x730: a cell byte per stage and row, and a "done" byte for each. */
typedef struct {
    u8 cells[0x28];
    u8 done[0x28];
} Grid;

/* The results sequence at Game+0x780. */
typedef struct {
    u8 pad0[4];
    u8 state4;
    u8 pad5[0x14 - 0x5];
    s16 value14;
    s16 value16;
    u8 pad18[0x56 - 0x18];
    u8 ranks56[0x78 - 0x56]; /* one rank per entry, recorded by fn_800D640C */
    u32 bits78[1];           /* one bit per entry, most significant first */
    s8 count7C;              /* entries recorded */
    s8 index7D;
    u8 pad7E;
    u8 rank7F; /* the rounded average */
    s16 bonus80;
} Results;

/* The words of Game this file touches, by offset; game.h names only some of them. */
typedef struct {
    u8 pad0[0xE4];
    s16 valueE4;
    s16 valueE6;
    u8 padE8[0xF1 - 0xE8];
    s8 difficultyF1;
    u8 padF2[0xF8 - 0xF2];
    s32 valueF8;
    u8 padFC[0x730 - 0xFC];
    Grid grid730;
    Results results780;
    u8 pad804[0x9C8 - 0x804];
    s32 value9C8;
    u8 pad9CC[0xA8C - 0x9CC];
    u32 flagsA8C;
    u8 padA90[0xC8C - 0xA90];
    s8 stageC8C;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

extern s16 lbl_802281D4[];
extern s32 lbl_802281E0[];
extern s32 lbl_802281F4[];
extern s32 lbl_80228208[];
extern s32 lbl_80228228[];
extern s32 lbl_8022823C[];
extern s32 lbl_80228250[];
extern s32 lbl_8022826C[];
extern s32 lbl_80228288[];

void *fn_800D6CE4(s32 x, s32 y, s32 a, f32 scale, s32 b);
void fn_800D6DDC(s32 x, s32 y, s32 a, f32 scale, s32 value, s32 b);
s32 fn_80114B28(void);
s32 fn_80114B70(void);

s32 fn_80114120(void) {
    Results *res = &GW->results780;
    Grid *g = &GW->grid730;

    switch (res->state4) {
    case 0: {
        f32 sum;
        s16 i;
        s16 n;

        GW->flagsA8C &= ~0x04000000;
        sum = 0.0f;
        res->rank7F = 0;
        res->bonus80 = 0;
        for (i = 0; i < res->count7C; i++) {
            sum += (s32)res->ranks56[i];
        }
        if (res->count7C != 0) {
            f32 average = sum / res->count7C;
            s32 whole = average;
            average -= whole;
            if (average >= 0.5) {
                whole++;
            }
            res->rank7F = whole;
            res->bonus80 = lbl_802281D4[res->rank7F];
        }
        n = 0;
        for (i = 0; i < res->count7C; i++) {
            if (res->bits78[i >> 5] & (0x80000000 >> (i & 31))) {
                n++;
            }
        }
        if (g->cells[GW->stageC8C + GW->difficultyF1 * 10] > res->rank7F
            || (g->done[GW->stageC8C + GW->difficultyF1 * 10] == 0 && n >= res->count7C)) {
            if (g->cells[GW->stageC8C + GW->difficultyF1 * 10] == 5) {
                g->cells[GW->stageC8C + GW->difficultyF1 * 10] = res->rank7F;
            } else {
                g->cells[GW->stageC8C + GW->difficultyF1 * 10] = res->rank7F | 0x80;
            }
        }
        res->index7D = 0;
        res->value14 = 0;
        res->value16 = 0;
        res->state4++;
        break;
    }
    case 1:
        if (--res->value14 < 0) {
            res->value14 = 10;
            if (GW->results780.bits78[res->index7D >> 5] & (0x80000000 >> (res->index7D & 31))) {
                fn_800D6CE4((s16)(s32)(res->index7D * 27.0f + 64.0f), 0x44, 3, 0.7f, 0x16E);
            } else {
                fn_800D6CE4((s16)(s32)(res->index7D * 27.0f + 64.0f), 0x44, 3, 0.7f,
                            lbl_802281E0[GW->results780.ranks56[res->index7D]]);
                res->value16++;
            }
            res->index7D++;
            if (res->index7D >= res->count7C) {
                if (res->value16 == 0) {
                    if (g->done[GW->stageC8C + GW->difficultyF1 * 10] == 0) {
                        g->done[GW->stageC8C + GW->difficultyF1 * 10] = 1;
                    }
                }
                res->value14 = 0;
                res->state4++;
            }
        }
        break;
    case 2:
        if (++res->value14 >= 30) {
            fn_800D6CE4(-0x100, 0x88, 1, 1.8f, 0x7E);
            fn_800D6CE4(-0xBB, 0x88, 1, 1.8f, 0xAE);
            fn_800D6CE4(-0xD9, 0xA8, 1, 0.8f, 0xCE);
            res->value14 = 0;
            res->state4++;
        }
        break;
    case 3:
        if (++res->value14 >= 30) {
            if (res->value16 == 0) {
                fn_800D6CE4(0xEA, 0x78, 2, 1.8f, 0x16E);
            } else {
                fn_800D6CE4(0xEA, 0x78, 2, 1.8f, lbl_802281E0[res->rank7F]);
            }
            fn_800D6CE4((s16)(s32)(lbl_80228228[res->rank7F] + 319.59998f),
                        (s16)(s32)(lbl_8022823C[res->rank7F] + 171.0f), 0, 1.5f,
                        lbl_802281F4[res->rank7F]);
            res->value14 = 0;
            res->state4++;
        }
        break;
    case 4:
        switch (++res->value14) {
        case 30:
            if (GW->stageC8C == 6) {
                fn_800D6CE4(-0xD2, 0x102, 1, 1.5f, lbl_80228208[6]);
                fn_800D6CE4(-0x92, 0x102, 1, 1.5f, lbl_80228208[GW->stageC8C + 1]);
            } else {
                fn_800D6CE4(-0xA2, 0x102, 1, 1.5f, lbl_80228208[GW->stageC8C]);
            }
            fn_800D6CE4(-0x7A, 0x102, 1, 1.5f, 0xAA);
            break;
        case 55:
            fn_800D6DDC(0x12C, 0x102, 2, 1.5f, (s16)lbl_80228288[GW->stageC8C], 0x80);
            fn_800D6CE4(0x1A4, 0x102, 2, 1.5f, 0x7D);
            GW->valueF8 += lbl_80228288[GW->stageC8C];
            res->value14 = 0;
            res->state4++;
            break;
        }
        break;
    case 5:
        if (res->value14 == 0 && !fn_80114B28()) {
            res->state4++;
            break;
        }
        switch (++res->value14) {
        case 30:
            fn_800D6CE4(-0xE8, 0x134, 1, 1.5f, 0x1E5);
            if (res->value16 == 0) {
                fn_800D6CE4(-0xAC, 0x120, 1, 1.0f, 0x16E);
            } else {
                fn_800D6CE4(-0xAC, 0x120, 1, 1.0f, 0xC2);
            }
            fn_800D6CE4(-0x7B, 0x134, 1, 1.5f, 0xAA);
            break;
        case 55:
            fn_800D6CE4(0x1A3, 0x134, 2, 1.5f, 0x7D);
            if (res->value16 == 0) {
                fn_800D6DDC(0x12B, 0x134, 2, 1.5f, (s16)(lbl_80228250[GW->stageC8C] * 2), 0x80);
                GW->valueF8 += lbl_80228250[GW->stageC8C] * 2;
            } else {
                fn_800D6DDC(0x12B, 0x134, 2, 1.5f, (s16)lbl_80228250[GW->stageC8C], 0x80);
                GW->valueF8 += lbl_80228250[GW->stageC8C];
            }
            res->value14 = 0;
            res->state4++;
            break;
        }
        break;
    case 6:
        if (res->value14 == 0 && !fn_80114B70()) {
            res->state4++;
            break;
        }
        switch (++res->value14) {
        case 30:
            fn_800D6CE4(-0x110, 0x18E, 1, 0.9f, 0xDB);
            fn_800D6CE4(-0xF2, 0x166, 1, 1.5f, 0x1E6);
            fn_800D6CE4(-0x7A, 0x166, 1, 1.5f, 0xAA);
            break;
        case 55:
            fn_800D6DDC(0x12A, 0x166, 2, 1.5f, 3000, 0x80);
            fn_800D6CE4(0x1A2, 0x166, 2, 1.5f, 0x7D);
            GW->valueF8 += lbl_8022826C[GW->stageC8C];
            res->value14 = 0;
            res->state4++;
            break;
        }
        break;
    case 7:
        if (++res->value14 >= 240) {
            GW->value9C8 += res->bonus80;
            GW->flagsA8C &= ~0x04000000;
            GW->valueE4 = GW->valueE6;
            return 1;
        }
        break;
    }
    return 0;
}
