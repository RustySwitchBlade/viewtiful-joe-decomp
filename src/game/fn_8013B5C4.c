#include "game.h"

void fn_800F93A4(s32, s32, s32, s32, s32);
void fn_8018A344(s32, s32);
extern f32 lbl_80207208[];

void fn_8013B5C4(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    fn_8018A344(1, 0);
    fn_800F93A4(((u8 *)player), 2, 0, 1, 0);
    player->position184.z = lbl_80207208[0];
    player->flags7A8 |= 0x20;
    player->flags8C &= 0xFFFFEFFF;
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
