#include "game.h"

s32 fn_80192A6C(void);
void fn_8019C7CC(s32);

void fn_800F87D4(s32 arg0) {
    GameEntity *player = &lbl_802C6280;
    if (fn_80192A6C() == 0) {
        player->flags17C &= 0x8FFFFFFF;
    }
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        fn_8019C7CC(arg0);
    }
}
