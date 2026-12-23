#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_80094254(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f12;
    f32 var_f0;
    f32 var_f0_2;
    u8 temp_r11;

    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x91));
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x320;
    switch ((s32) temp_r11) {
    case 1:
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 12.0f;
        fn_800FE8C0(arg0, 1, 0);
        break;
    case 2:
        if ((*(f32 *)((u8 *)arg0 + 0x68)) < (*(f32 *)((u8 *)arg0 + 0x7B4))) {
            var_f0 = -4.0f;
        } else {
            var_f0 = 4.0f;
        }
        (*(f32 *)((u8 *)arg0 + 0x7F0)) = var_f0;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 5.0f;
        fn_800FE8C0(arg0, 1, 0);

    default:
        if ((*(f32 *)((u8 *)arg0 + 0x68)) < (*(f32 *)((u8 *)arg0 + 0x7B4))) {
            var_f0_2 = -3.0f;
        } else {
            var_f0_2 = 3.0f;
        }
        (*(f32 *)((u8 *)arg0 + 0x7F0)) = var_f0_2;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 10.0f;
        fn_800FE8C0(arg0, 1, 0);
        break;
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x304)) == (s32) player->id30C) {
        temp_f12 = player->transform.position.y - player->referenceY;
        if (temp_f12 < 0.0f) {
            if (!(-temp_f12 < 15.0f)) {

            } else {
                goto block_17;
            }
        } else if (temp_f12 < 15.0f) {
block_17:
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
            __asm__ volatile("" ::: "memory");
            (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
        }
    }
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
}
