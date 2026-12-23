#include "game.h"

void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FCE30[];
extern f64 lbl_801FCE38[];

void fn_8007BB24(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 var_f12;
    register u16 temp_r9 asm("r9");

    if ((s16) (*(s16 *)((u8 *)arg0 + 0x6EA)) != 0) {
        var_f12 = player->position184.z - (*(f32 *)((u8 *)arg0 + 0x18C));
        if (var_f12 < lbl_801FCE30[0]) {
            var_f12 = -var_f12;
        }
        if ((var_f12 <= lbl_801FCE38[0])) {
            temp_r9 = (*(u16 *)((u8 *)arg0 + 0xFAC)) - 0x65;
            (*(u16 *)((u8 *)arg0 + 0xFAC)) = temp_r9;
            if (temp_r9 & 0x8000) {
                fn_800FE8C0(arg0, 3, 0);
                return;
            }
            fn_800FE8C0(arg0, 1, 0);
        }
    }
}
