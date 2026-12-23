#include "game.h"

void fn_800FA4B4(s32);
void fn_800FA4D4(s32, s32);

void fn_800D7464(void) {
    GameEntity *player = &lbl_802C6280;
    (*(u16 *)(((u8 *)player) + 0x28F6)) = 1;
    fn_800FA4D4(((u8 *)player), 0);
    fn_800FA4B4(((u8 *)player));
}
