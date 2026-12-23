#include "game.h"
#include "game_entity.h"

extern s32 lbl_8026E954[];
extern s32 lbl_8026E958[];
void fn_800E2A84(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);

/* When bit 0x10 of lbl_8026E954 (lbl_8026E958 if flags574 lacks 0x10) is set and the entity's kind90 isn't 0: puts the
 * player at pos and turns it to rot, each only if it isn't NULL, sets 4 in flagsA70 and returns 1. Otherwise returns 0. */
s32 fn_8018AC50(GameEntity *entity, GameVec3 *pos, GameVec3 *rot) {
    GameEntity *player = &lbl_802C6280;
    s32 enabled = 0;
    s32 config;

    if (lbl_803381B0->flags574 & 0x10) {
        config = lbl_8026E954[0];
    } else {
        config = lbl_8026E958[0];
    }
    if (config & 0x10) {
        enabled = 1;
    }
    if (entity->kind90 != 0 && enabled) {
        fn_800E2A84();
        fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
        if (pos != NULL) {
            player->position184 = player->position1F0 = player->transform.position = *pos;
            player->referenceY = player->position184.y;
        }
        if (rot != NULL) {
            *(GameVec3 *)&player->value190 = player->rotation1FC = player->transform.rotation = *rot;
            player->angle2EC = player->angle194;
        }
        lbl_803381B0->flagsA70 |= 4;
        return 1;
    }
    return 0;
}
