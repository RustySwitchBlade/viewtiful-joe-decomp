#include "game.h"

s32 fn_800E348C(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);
f32 fn_800E9358(s32, GameVec3 *, f32, f32);
void fn_800FE8D8(s32, s32, s32, s32, s32);
s32 fn_8019D630();

void fn_80060B30(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 var_f0;
    f32 var_f13;
    u16 temp_r0_2;
    u16 temp_r9;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x93));
    switch ((s32) temp_r0) {
    case 0:
        fn_800E348C(arg0, 0, 0, 0x11, 6);
        temp_r0_2 = (*(u16 *)((u8 *)arg0 + 0x98)) + ((fn_8019D630() & 0xF) + 0x1E);
        (*(u8 *)((u8 *)arg0 + 0x93)) = 1U;
        (*(u16 *)((u8 *)arg0 + 0x9C)) = temp_r0_2;

    case 1:
        var_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) + fn_800E9358(arg0 + 0x60, &player->transform.position, (*(f32 *)((u8 *)arg0 + 0x70)), 0.10471976f);
        (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
        if ((var_f0 >= 3.1415927f)) {
            do {
                var_f0 -= 6.2831855f;
            } while ((var_f0 >= 3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
        }
        var_f13 = (*(f32 *)((u8 *)arg0 + 0x70));
        if ((var_f13 <= -3.1415927f)) {
            do {
                temp_f0 = var_f13 + 6.2831855f;
                var_f13 = temp_f0;
            } while ((temp_f0 <= -3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0x70)) = temp_f0;
        }
        temp_r9 = (*(u16 *)((u8 *)arg0 + 0x9C));
        if ((s32) temp_r9 == 0) {
            fn_800FE8D8(arg0, 1, 3, 1, 0);
        } else {
            (*(u16 *)((u8 *)arg0 + 0x9C)) = (u16) (temp_r9 - 1);
        }
        break;
    }
    fn_800E36CC(arg0);
}
