#include "game.h"

void fn_8018ECA4(s32, s32, s32);

void fn_8018EC5C(s32 arg0, s32 arg1) {
    GameEntity *player = &lbl_802C6280;
    s32 temp_r9;

    temp_r9 = lbl_803381B0->flagsA70 & 0x08000000;
    if (temp_r9 == 0) {
        fn_8018ECA4(((u8 *)player), arg0, arg1);
    }
}
