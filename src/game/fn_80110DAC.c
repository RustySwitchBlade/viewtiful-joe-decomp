#include "game.h"

typedef struct Scene {
    u8 pad0[0x93];
    u8 state;
    u8 pad94[8];
    s16 timer;
} Scene;

typedef struct ResultWork {
    u8 pad0[0xF2];
    u16 continues;
    u8 padF4[0x158 - 0xF4];
    u8 stage158;
    u8 area159;
    u8 pad15A[0xC8C - 0x15A];
    u8 stageC8C;
    u8 areaC8D;
    u8 padC8E[0xC97 - 0xC8E];
    u8 valueC97;
} ResultWork;

#define WORK ((ResultWork *)lbl_803381B0)

void *memset();
void fn_800E28FC(u32, s32, s32, s32, s32);

void fn_80110DAC(Scene *scene)
{
    Game *game = lbl_803381B0;
    u8 *save = (u8 *)game + 0x36C;

    switch (scene->state) {
    case 0:
        scene->timer = 80;
        game->flagsA98 |= 0x400;
        scene->state++;
        break;
    case 1:
        if (--scene->timer == 40) {
            fn_800E28FC(0x04000000, 0, 0xFF, 40, 0);
        }
        if (scene->timer < 0) {
            if (--WORK->continues & 0x8000) {
                WORK->continues = 0;
            }
            memset(save, 0, 0x208);
            lbl_803381B0->flagsA80 |= 0x8000;
            lbl_803381B0->flagsA80 |= 0x03EF0000;
            lbl_803381B0->value52478 = 1.0f;
            scene->state++;
        }
        break;
    case 2:
        game->flagsA70 = (game->flagsA70 & ~0x4000) | 0x8000;
        ((ResultWork *)game)->valueC97 = 1;
        WORK->stage158 = WORK->stageC8C;
        WORK->area159 = WORK->areaC8D;
        scene->state++;
        break;
    }
}
