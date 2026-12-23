#include "game.h"

f32 fn_800E9F74(s32, f32);
void fn_800FE808(s32, f32, f32);
void fn_800FE8C0(s32, s32, s32);

void fn_8008DA90(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 read_7;
    register f32 temp_f1 asm("fr1");
    f32 temp_f1_2;
    register f32 temp_f31 asm("fr31");
    register f32 var_f0 asm("fr0");
    register u32 temp_r10 asm("r10");

    temp_r10 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    switch ((s32) temp_r10) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x830)) = temp_r10;
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF7FFF);
        (*(u8 *)((u8 *)arg0 + 0x7E7)) = 2;
        (*(s32 *)((u8 *)arg0 + 0x7E8)) = 0x80000100;
        if (player->transform.position.z > (*(f32 *)((u8 *)arg0 + 0x68))) {
            (*(u8 *)((u8 *)arg0 + 0x92)) = 2U;
            var_f0 = -24.64f;
        } else {
            var_f0 = 24.64f;
            (*(u8 *)((u8 *)arg0 + 0x92)) = 1U;
        }
        (*(f32 *)((u8 *)arg0 + 0x7B4)) = var_f0;
        __asm__ volatile("" ::: "memory");
        if (!(player->transform.position.z > (*(f32 *)((u8 *)arg0 + 0x68)))) {
        case 1:
            read_7 = (*(f32 *)((u8 *)arg0 + 0x70));
            fn_800FE808(arg0, (*(f32 *)((u8 *)arg0 + 0x7B4)) * temp_f31, read_7);
            temp_f1 = fn_800E9F74(2, (*(f32 *)((u8 *)arg0 + 0x7B4)) - temp_f31);
            (*(f32 *)((u8 *)arg0 + 0x7B4)) = temp_f1;
            if (temp_f1 < 0.0f) {
                (*(f32 *)((u8 *)arg0 + 0x7B4)) = (f32) 0.0f;
            }
            if (((*(f32 *)((u8 *)arg0 + 0x7B4)) <= 0.0f) && ((*(f32 *)((u8 *)arg0 + 0x64)) <= (*(f32 *)((u8 *)arg0 + 0x2D4)))) {
                fn_800FE8C0(arg0, 1, 0);
                return;
            }
        } else {
        case 2:
            fn_800FE808(arg0, (*(f32 *)((u8 *)arg0 + 0x7B4)) * temp_f31, (*(f32 *)((u8 *)arg0 + 0x70)));
            temp_f1_2 = fn_800E9F74(2, (*(f32 *)((u8 *)arg0 + 0x7B4)) + temp_f31);
            (*(f32 *)((u8 *)arg0 + 0x7B4)) = temp_f1_2;
            if (temp_f1_2 > 0.0f) {
                (*(f32 *)((u8 *)arg0 + 0x7B4)) = (f32) 0.0f;
            }
            if (((*(f32 *)((u8 *)arg0 + 0x7B4)) >= 0.0f) && ((*(f32 *)((u8 *)arg0 + 0x64)) <= (*(f32 *)((u8 *)arg0 + 0x2D4)))) {
                fn_800FE8C0(arg0, 1, 0);
            }
            return;
        }
        break;
    }
}
