#include "game.h"

void fn_800C42C4(s32);
void fn_8019CAC0(s32);
extern f32 lbl_80201178[];
extern f32 lbl_8020117C[];
extern u8 lbl_802211F8[];

void fn_800D1760(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)arg0 + 0xD0)) & 1;
    if (temp_r9 != 0) {
        fn_8019CAC0(arg0);
        return;
    }
    ((void (**)(void *))lbl_802211F8)[(*(u8 *)((u8 *)arg0 + 0xA4))](arg0);
    fn_800C42C4(arg0);
    if (((*(f32 *)((u8 *)arg0 + 0xB4)) < lbl_80201178[0]) || (((*(f32 *)((u8 *)arg0 + 0xA8)) < lbl_80201178[0]) && ((*(f32 *)((u8 *)arg0 + 0xAC)) < lbl_80201178[0]) && ((*(f32 *)((u8 *)arg0 + 0xB0)) < lbl_80201178[0]))) {
        fn_8019CAC0((s32) arg0);
    }
    if (((*(f32 *)((u8 *)arg0 + 0x98)) <= lbl_8020117C[0])) {
        fn_8019CAC0((s32) arg0);
    }
}
