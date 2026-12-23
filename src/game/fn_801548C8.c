#include "game.h"

void *fn_800F4A14(s32, s32);

void fn_801548C8(void) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f13;
    f32 temp_f13_2;
    void *temp_r30;
    void *temp_r3;

    temp_r30 = fn_800F4A14(0x62, 0);
    temp_r3 = fn_800F4A14(0x62, 1);
    temp_f13 = (*(f32 *)((u8 *)temp_r30 + 0x18C));
    if (player->position184.z > temp_f13) {
        player->position184.z = temp_f13;
    }
    temp_f13_2 = (*(f32 *)((u8 *)temp_r3 + 0x18C));
    if (player->position184.z < temp_f13_2) {
        player->position184.z = temp_f13_2;
    }
}
