#include "game.h"

typedef struct {
    u8 pad0[0xC1];
    u8 stateC1;
    u8 padC2[0xDC - 0xC2];
    s32 valueDC;
    u16 valueE0;
    u16 valueE2;
    u16 valueE4;
    u16 valueE6;
    u8 valueE8;
    u8 padE9[0xEB - 0xE9];
    u8 valueEB;
    u8 valueEC;
    u8 valueED;
    u8 padEE[0xF1 - 0xEE];
    s8 difficultyF1;
    u16 valueF2;
    u32 flagsF4;
    u8 padF8[0x158 - 0xF8];
    s8 stage158;
    s8 area159;
    s8 stage15A;
    s8 area15B;
    u8 pad15C[0xC8C - 0x15C];
    s8 stageC8C;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)

void fn_800D74AC(void);
void fn_8011A03C(void);
s32 fn_80120964(void);
void fn_8011A15C(void);
void fn_800D94E0(void);

/* Gives a group of Game's fields their starting values, picks the stage and area in stage158/area159 and calls
   fn_800D94E0, which loads them. */
void fn_800D8B9C(void)
{
    if (GAME->difficultyF1 == 0) {
        GAME->valueE4 = GAME->valueE6 = 10;
    } else {
        GAME->valueE4 = GAME->valueE6 = 5;
    }
    GAME->valueE0 = GAME->valueE2 = 500;
    GAME->valueDC = 0;
    GAME->valueE8 = 3;
    GAME->valueEB = 10;
    GAME->valueEC = 3;
    GAME->valueED = 3;
    GAME->flagsF4 = 0x67;
    if (GAME->difficultyF1 == 0) {
        GAME->valueF2 = 4;
    } else {
        GAME->valueF2 = 2;
    }
    GAME->stage158 = 0;
    GAME->area159 = 4;
    GAME->stageC8C = -1;
    fn_800D74AC();
    if (lbl_803381B4 & 0x800000) {
        fn_8011A03C();
        if (GAME->stage15A == 0 && GAME->area15B == 0) {
            GAME->stage158 = 0;
            GAME->area159 = 0;
        } else if (GAME->stage15A == 0 && GAME->area15B == 4 && GAME->difficultyF1 == 0) {
            GAME->stage158 = 0;
            GAME->area159 = 4;
        } else {
            u32 *flags = &lbl_803381B4;

            GAME->stage158 = 8;
            GAME->area159 = 0;
            *flags |= 0x100000;
        }
    }
    fn_80120964();
    fn_8011A15C();
    fn_800D94E0();
    GAME->stateC1 = 1;
}
