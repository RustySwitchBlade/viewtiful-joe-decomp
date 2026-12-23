#include "game.h"

void fn_80192CE4(s16 arg0) {
    GameEntity *player = &lbl_802C6280;
    (*(u16 *)(((u8 *)player) + 0x111A)) = arg0;
    player->flags7A8 |= 0x10000000;
    if ((s16) (*(s16 *)((u8 *)lbl_803381B0 + 0xE0)) <= 0) {
        (*(u16 *)(((u8 *)player) + 0x111C)) = 0;
        player->flags8C = (player->flags8C | 0x10) & 0xFFFFF8FF;
    } else {
        (*(u16 *)(((u8 *)player) + 0x111C)) = 0xBE;
    }
    player->flags7A8 |= 0x10;
}
