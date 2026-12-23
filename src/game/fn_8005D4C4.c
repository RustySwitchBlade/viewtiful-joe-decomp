#include "game.h"

f32 fn_800E90A4(void *, void *);
extern f32 lbl_801FAF90[];
extern f32 lbl_801FAF94[];

s32 fn_8005D4C4(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f1;
    s32 var_r3;

    temp_f1 = fn_800E90A4((u8 *)arg0 + 0x60, (u8 *)player + 0x60);
    if ((lbl_803381B0->flagsAA4 & 0x40000000) && (temp_f1 < lbl_801FAF90[0])) {
        if (player->transform.rotation.y < lbl_801FAF94[0]) {
            if (((*(f32 *)((u8 *)arg0 + 0x70)) >= lbl_801FAF94[0])) {
                return 1;
            }
            goto block_6;
        }
        var_r3 = 1;
        if (!((*(f32 *)((u8 *)arg0 + 0x70)) <= lbl_801FAF94[0])) {
            goto block_6;
        }

        return var_r3;
    }
block_6:
    var_r3 = 0;
    return var_r3;
}
