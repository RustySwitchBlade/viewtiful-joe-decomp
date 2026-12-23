#include "game.h"

void *fn_800F4A14(s32, s32);
extern f32 lbl_80209238[];

void fn_80153DAC(void) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f13;
    f32 temp_f13_2;
    void *temp_r31;
    void *temp_r3;

    temp_r31 = fn_800F4A14(0x62, 0);
    temp_r3 = fn_800F4A14(0x62, 1);
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        temp_f13 = (*(f32 *)((u8 *)temp_r31 + 0x18C));
        if (player->position184.z > temp_f13) {
            player->position184.z = temp_f13 - lbl_80209238[0];
        }
        temp_f13_2 = (*(f32 *)((u8 *)temp_r3 + 0x18C));
        if (player->position184.z < temp_f13_2) {
            player->position184.z = temp_f13_2 + lbl_80209238[0];
        }
    }
}
