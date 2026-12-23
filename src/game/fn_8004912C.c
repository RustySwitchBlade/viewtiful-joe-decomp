#include "game.h"

void fn_80018CF0(s32, s32, s32);
void fn_800A1B68(s32);
extern f32 lbl_801F9D94[];
extern f32 lbl_801F9D98[];
extern u8 lbl_80216D1C[];

void fn_8004912C(void *arg0) {
    f32 temp_f13;
    f32 temp_f31;

    (*(u8 *)((u8 *)arg0 + 0x95)) = 0;
    fn_80018CF0(arg0, 0, 0);
    ((void (**)(void *))lbl_80216D1C)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7DC));
    temp_f31 = lbl_801F9D94[0];
    if (temp_f13 < temp_f31) {
        fn_800A1B68(arg0);
        (*(f32 *)((u8 *)arg0 + 0x7DC)) = temp_f31;
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFEFF);
        return;
    }
    (*(f32 *)((u8 *)arg0 + 0x7DC)) = (f32) (temp_f13 - lbl_801F9D98[0]);
}
