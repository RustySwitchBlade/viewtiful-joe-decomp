#include "game.h"

void fn_8009FC80(void) {
    Game *game = lbl_803381B0;
    (*(u16 *)((u8 *)game + 0x52588)) = 0;
    game->flagsA70 &= 0xFFFFFF7F;
}
