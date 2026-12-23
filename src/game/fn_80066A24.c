#include "game.h"

void fn_80067D0C(s32);
void fn_80068610(s32, f32, f32);
f32 fn_800E9358(s32, GameVec3 *, f32, f32);
f32 fn_800E9510(s32, GameEntity *);
void fn_800FE8C0(s32, s32, s32);
s32 fn_80126AC0(u16, s32);
void fn_8012A688(s32, s32, s32, s32, s32);
void fn_8012A7CC(s32, s32, s32, s16);
extern f32 lbl_80338110;

void fn_80066A24(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f13;

    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0x97) {
        fn_8012A688((arg0 + 0xB4C), 0, arg0, 0, 0);
        fn_8012A7CC((arg0 + 0xB4C), arg0 + 0x19C, 0x80, fn_80126AC0((u16) (s8) (*(u8 *)((u8 *)arg0 + 0x795)), 0));
    }
    fn_80067D0C(arg0);
    var_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) + fn_800E9358(arg0 + 0x60, &player->transform.position, (*(f32 *)((u8 *)arg0 + 0x70)), lbl_80338110 * 0.06981317f);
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
    fn_80068610(arg0, 0.0f, 0.5f);
    temp_f1 = fn_800E9510(arg0, ((u8 *)player));
    if ((temp_f1 > -0.017453292f) && (temp_f1 < 0.017453292f)) {
        fn_800FE8C0(arg0, 1, 0);
    }
}
