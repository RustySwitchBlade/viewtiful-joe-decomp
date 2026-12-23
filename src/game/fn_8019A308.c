#include "game.h"

void fn_800FE8C0(s32, s32, s32);
void fn_8019A968(void);

void fn_8019A308(s32 arg0) {
    GameEntity *player = &lbl_802C6280;
    fn_8019A968();
    lbl_803381B0->flagsA98 &= 0xFFFFFEFF;
    (*(f32 *)(((u8 *)player) + 0x194)) = (f32) 0.0f;
    player->angle2EC = 0.0f;
    fn_800FE8C0(arg0, 3, 0);
}
