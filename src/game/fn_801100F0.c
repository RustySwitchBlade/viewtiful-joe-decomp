#include "game.h"

void fn_800D741C(void);
void fn_801208B0(s32);

void fn_801100F0(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    fn_800D741C();
    player->value110C = 0;
    fn_801208B0(player->handle7FC);
    player->handle7FC = NULL;
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
