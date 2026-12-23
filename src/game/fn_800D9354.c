#include "game.h"

/* The fields of Game that this function uses. */
typedef struct StageGame {
    u8 pad0[0x128];
    u32 flags128;
    u8 pad12C[0x158 - 0x12C];
    s8 stage158;
    s8 area159;
    u8 pad15A[0xC8C - 0x15A];
    s8 stageC8C;
    s8 areaC8D;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)

/*
 * Compares the stage and area being loaded (stage158/area159) with the current ones (stageC8C/areaC8D) and returns
 * whether fn_800D94E0 puts stage 8 in between. For some pairs also sets bit 0x100000 of lbl_803381B4, and once bit 4
 * of flags128.
 */
s32 fn_800D9354(void)
{
    u32 *flags;

    switch (GAME->stage158) {
    case 0:
        if (GAME->stageC8C == 6) {
            if (GAME->areaC8D == 4 && GAME->area159 == 4) {
                return 1;
            }
        }
        if (GAME->area159 == 2) {
            flags = &lbl_803381B4;
            *flags |= 0x100000;
        }
        if (GAME->areaC8D != 4) {
            return 1;
        }
        break;
    case 1:
    case 2:
    case 4:
        if (GAME->area159 == 2) {
            flags = &lbl_803381B4;
            *flags |= 0x100000;
        }
        return 1;
    case 3:
        if (GAME->stageC8C != 3) {
            return 1;
        }
        if (GAME->areaC8D == 1 && GAME->area159 == 3 && !(GAME->flags128 & 4)) {
            GAME->flags128 |= 4;
            return 1;
        }
        if (GAME->areaC8D == 0 && GAME->area159 == 2) {
            flags = &lbl_803381B4;
            *flags |= 0x100000;
            return 1;
        }
        break;
    case 5:
        if (GAME->stageC8C != 5) {
            return 1;
        }
        if (GAME->areaC8D == 4 && GAME->area159 == 5) {
            flags = &lbl_803381B4;
            *flags |= 0x100000;
            return 1;
        }
        break;
    case 6:
        if (GAME->stageC8C != 6) {
            return 1;
        }
        if (GAME->areaC8D == 0 && GAME->area159 == 3) {
            return 1;
        }
        if (GAME->areaC8D == 3 && GAME->area159 == 2) {
            flags = &lbl_803381B4;
            *flags |= 0x100000;
            return 1;
        }
        break;
    }
    return 0;
}
