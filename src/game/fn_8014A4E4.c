#include "game.h"

void *fn_800F49B4(s32);
void fn_80129D10(s32, s32);

void fn_8014A4E4(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 temp_f0_2;
    u8 temp_r0;
    void *temp_r3;
    void *temp_r3_2;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r0) {
    case 1:
        fn_80129D10(1, 7);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 2:
        temp_r3 = fn_800F49B4(0x1F);
        if (temp_r3 != NULL) {
            temp_f0 = (*(f32 *)((u8 *)temp_r3 + 0x184)) + 6.0f;
            (*(f32 *)((u8 *)temp_r3 + 0x184)) = temp_f0;
            if (temp_f0 > 150.0f) {
                (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
                (*(u8 *)((u8 *)arg0 + 0xCD)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xCD)) + 1);
                return;
            }
        }
    case 0:
        return;
    case 3:
        fn_80129D10(1, 8);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 4:
        temp_r3_2 = fn_800F49B4(0x1F);
        if ((temp_r3_2 != NULL) && (player->position184.z > (*(f32 *)((u8 *)temp_r3_2 + 0x18C)))) {
            temp_f0_2 = (*(f32 *)((u8 *)temp_r3_2 + 0x184)) - 6.0f;
            (*(f32 *)((u8 *)temp_r3_2 + 0x184)) = temp_f0_2;
            if (temp_f0_2 < 0.0f) {
                (*(f32 *)((u8 *)temp_r3_2 + 0x184)) = (f32) 0.0f;
                (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
            }
        }
        break;
    }
}
