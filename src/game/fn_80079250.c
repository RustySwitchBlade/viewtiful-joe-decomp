#include "game.h"

void fn_80005378(s32, s32, f32);
void fn_800A28EC(s32, s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
s32 fn_801208B0(s32);
void fn_8019C5C0(s32);
extern u8 lbl_8021A528[];
extern f32 lbl_8021A544[];
extern u8 lbl_8021A560[];

void fn_80079250(void *arg0) {
    Game *game = lbl_803381B0;
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f10;
    f32 temp_f13;
    f32 temp_f13_2;
    u16 temp_r0;
    u8 temp_r0_2;

    temp_f10 = game->value52484;
    (*(f32 *)((u8 *)arg0 + 0x100)) = (f32) game->value52478;
    temp_r0 = game->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) != 2) {
            if ((*(f32 *)((u8 *)arg0 + 0x64)) > (*(f32 *)((u8 *)arg0 + 0x2E0))) {
                (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
            }
            temp_f0 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (2.0f * temp_f10);
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f0;
            if (temp_f0 < -20.0f) {
                (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -20.0f;
            }
            temp_f0_2 = ((*(f32 *)((u8 *)arg0 + 0x7EC)) * temp_f10) + (*(f32 *)((u8 *)arg0 + 0x64));
            temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 150.0f;
            (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f0_2;
            if (temp_f0_2 < temp_f13_2) {
                register s32 zero asm("r0");
                if (((s32) (*(s32 *)((u8 *)arg0 + 0x7E8)) < 0) && ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) != 1)) {
                    fn_80005378(2, 0x1E, 30.0f);
                }
                temp_f0_3 = (*(f32 *)((u8 *)arg0 + 0x2D4)) + 150.0f;
                zero = 0;
                (*(u8 *)((u8 *)arg0 + 0x7E7)) = zero;
                (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 0.0f;
                (*(f32 *)((u8 *)arg0 + 0x260)) = temp_f0_3;
                (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f0_3;
                __asm__ volatile("" ::: "memory");
                (*(s32 *)((u8 *)arg0 + 0x7E8)) = zero;
                __asm__ volatile("" ::: "memory");
                (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) 0.0f;
            } else if ((temp_f0_2 - temp_f13_2) > 10.0f) {
                (*(s32 *)((u8 *)arg0 + 0x7E8)) = 0x80000000;
            }
        }
        ((void (**)(void *))lbl_8021A560)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        if (((s32) (*(u8 *)((u8 *)arg0 + 0x95)) != 2) && ((u8) (*(u8 *)((u8 *)arg0 + 0x90)) <= 1U)) {
            if ((s16) (*(s16 *)((u8 *)arg0 + 0x9C)) <= 0) {
                fn_800DD9A0(arg0, lbl_8021A528);
            }
            fn_800FE970(player, arg0, 0, 0, lbl_8021A544[0], 0x20005800, 0xA);
        }
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        if ((s32) (*(s32 *)((u8 *)arg0 + 0x81C)) != 0) {
            fn_801208B0((*(s32 *)((u8 *)arg0 + 0x81C)));
        }
        (*(s32 *)((u8 *)arg0 + 0x81C)) = 0;
        fn_8019C5C0(arg0);
        return;
    }
    fn_800DD4C4(arg0);
}
