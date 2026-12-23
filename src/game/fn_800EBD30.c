#include "game.h"

void fn_800EBD30(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    s32 var_r0;

    if (player->flags8C & 0x10) {
        var_r0 = ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10) & 0xFFFFF8FF;
    } else {
        var_r0 = ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFFFEF) | 0x700;
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = var_r0;
    (*(u8 *)((u8 *)arg0 + 0x277)) = (u8) player->alpha277;
}
