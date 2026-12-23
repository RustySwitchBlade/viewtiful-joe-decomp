#include "game.h"

s32 fn_80192A6C(void);

void fn_80192D40(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    if (fn_80192A6C() == 1) {
        if (player->flags17C & 0xC00000) {
            player->flags17C = (player->flags17C | 0x01000000) & 0xFF3FFFFF;
        }
        if (player->flags17C & 0x180000) {
            player->flags17C = (player->flags17C | 0x200000) & 0xFFE7FFFF;
        }
    }
}
