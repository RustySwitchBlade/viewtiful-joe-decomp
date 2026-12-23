#include "game.h"

void fn_800F93A4(s32, s32, s32, s32, s32);
void fn_800FC5E0(s32);
void fn_8018A344(s32, s32);
extern f32 lbl_80207CF0[];

void fn_801444CC(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    s32 temp_r10;
    s32 var_r10;
    u8 temp_r0;

    temp_r0 = lbl_803381B0->modeC8C;
    var_r10 = 0;
    if ((s8) temp_r0 == 1) {
        var_r10 = 0x13;
    } else if ((s8) temp_r0 == 4) {
        var_r10 = 5;
    }
    temp_r10 = (*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) & (0x80000000U >> var_r10);
    if (temp_r10 != 0) {
        lbl_803381B0->flagsA8C |= 0x02000000;
        fn_8018A344(1, 0);
        fn_800F93A4(((u8 *)player), 5, 0, 0, 5);
        if (player->value7EC > lbl_80207CF0[0]) {
            player->value7EC = lbl_80207CF0[0];
        }
        fn_800FC5E0(0);
        (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
    }
}
