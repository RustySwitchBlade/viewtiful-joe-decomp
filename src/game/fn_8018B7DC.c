#include "game.h"

void fn_8018B7DC(void *arg0, s32 arg1) {
    GameEntity *player = &lbl_802C6280;
    if (arg1 & 1) {
        (*(f32 *)((u8 *)arg0 + 0x184)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x184)) + player->position184.x);
        (*(f32 *)((u8 *)arg0 + 0x188)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x188)) + player->referenceY);
        (*(f32 *)((u8 *)arg0 + 0x18C)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x18C)) + player->position184.z);
    }
    (*(f32 *)((u8 *)arg0 + 0x2D4)) = (f32) (*(f32 *)((u8 *)arg0 + 0x188));
}
