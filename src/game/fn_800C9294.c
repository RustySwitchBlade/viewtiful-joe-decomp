#include "game.h"

void PSVECAdd(s32, s32, s32);

void fn_800C9294(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    s32 temp_r3;

    temp_r3 = arg0 + 0x74;
    PSVECAdd(temp_r3, arg0 + 0x80, temp_r3);
    if ((s32) player->pad10E2[2] != 0) {
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xB4)) + 16.0f;
        (*(f32 *)((u8 *)arg0 + 0xB4)) = temp_f0;
        if ((temp_f0 >= 255.0f)) {
            (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) 255.0f;
            (*(u8 *)((u8 *)arg0 + 0xA4)) = 1;
        }
    }
}
