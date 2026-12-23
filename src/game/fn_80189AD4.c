#include "game.h"

void fn_8018996C(s32, s32);

void fn_80189AD4(void) {
    GameEntity *player = &lbl_802C6280;
    fn_8018996C(((u8 *)player), 0xE);
    player->pad278[0x47] = 0;
}
