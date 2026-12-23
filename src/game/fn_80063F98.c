#include "game.h"

f32 fn_800E9358(GameVec3 *, GameVec3 *, f32, f32);
void fn_80129E1C(s32, s32, s32);
extern f32 lbl_8033810C;

void fn_80063F98(void *arg0, void *arg1) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 var_f0;
    f32 var_f13;
    f32 var_f1;

    if ((s32) (*(u8 *)((u8 *)arg1 + 0x92)) == 0) {
        fn_80129E1C(arg0, 6, 0);
        (*(u8 *)((u8 *)arg1 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg1 + 0x92)) + 1);
    }
    var_f0 = (*(f32 *)((u8 *)arg1 + 0x70)) + fn_800E9358((arg0 + 0x60), &player->transform.position, (*(f32 *)((u8 *)arg1 + 0x70)) + (*(f32 *)((u8 *)arg0 + 0x70)), lbl_8033810C * 0.06981317f);
    (*(f32 *)((u8 *)arg1 + 0x70)) = var_f0;
    if ((var_f0 >= 3.1415927f)) {
        do {
            var_f0 -= 6.2831855f;
        } while ((var_f0 >= 3.1415927f));
        (*(f32 *)((u8 *)arg1 + 0x70)) = var_f0;
    }
    var_f13 = (*(f32 *)((u8 *)arg1 + 0x70));
    if ((var_f13 <= -3.1415927f)) {
        do {
            temp_f0 = var_f13 + 6.2831855f;
            var_f13 = temp_f0;
        } while ((temp_f0 <= -3.1415927f));
        (*(f32 *)((u8 *)arg1 + 0x70)) = temp_f0;
    }
    (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA14)) & 0xBFFFFFFF);
    var_f1 = fn_800E91BC((arg0 + 0x60), &player->transform.position) - ((*(f32 *)((u8 *)arg0 + 0x70)) + (*(f32 *)((u8 *)arg1 + 0x70)));
    if ((var_f1 >= 3.1415927f)) {
        do {
            var_f1 -= 6.2831855f;
        } while ((var_f1 >= 3.1415927f));
    }
    if ((var_f1 <= -3.1415927f)) {
        do {
            var_f1 += 6.2831855f;
        } while ((var_f1 <= -3.1415927f));
    }
    if ((var_f1 > -0.017453292f) && (var_f1 < 0.017453292f)) {
        (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA14)) | 0x40000000);
    }
}
