#include "game.h"

void fn_8011F584(s32);
extern u8 lbl_8023B7F8[];

void fn_8011D2D8(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    ((void (**)(void *))lbl_8023B7F8)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
    fn_8011F584(((u8 *)player));
}
