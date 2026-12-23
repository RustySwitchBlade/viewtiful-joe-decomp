#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800EC244(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 temp_f13;

    temp_f13 = lbl_803381B0->value52484;
    temp_f0 = (temp_f13 * 0.12f) + (*(f32 *)((u8 *)arg0 + 0x78));
    (*(f32 *)((u8 *)arg0 + 0x78)) = temp_f0;
    (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) ((temp_f13 * 0.6f) + (*(f32 *)((u8 *)arg0 + 0x80)));
    if ((temp_f0 >= 1.3f)) {
        (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) 1.0f;
    }
    if (((*(f32 *)((u8 *)arg0 + 0x80)) >= 2.0f)) {
        (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) 1.0f;
    }
    if (((s32) ((*(s32 *)(((u8 *)player) + 0x90)) & 0xFFFF0000) != 0x010E0000) || ((u8) player->state92 > 1U)) {
        fn_800FE8C0(arg0, 2, 0);
    }
}
