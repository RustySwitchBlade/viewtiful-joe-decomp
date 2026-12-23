#include "game.h"

void fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_800E36CC(s32);
void fn_800E9668(s32, s32);
void fn_8019C7CC(s32);
extern f32 lbl_80202A7C[];
extern f32 lbl_80202A80[];

void fn_800F4488(void *arg0) {
    f32 temp_f13;
    s32 var_r0;
    u8 temp_r0;
    void *temp_r30;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_r30 = (*(s32 *)((u8 *)arg0 + 0x250));
    switch ((s32) temp_r0) {
    case 0:
        fn_800E348C(arg0, 0, 0, 0x10, 0);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        if (fn_800E36CC(arg0) != 0) {
            fn_8019C7CC(arg0);
        }
        fn_800E9668(arg0, arg0 + 0x268);
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0xF4));
        if ((temp_f13 >= lbl_80202A7C[0]) && (temp_f13 <= lbl_80202A80[0])) {
            var_r0 = (*(s32 *)((u8 *)arg0 + 0x8C)) | 4;
        } else {
            var_r0 = (*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFFFFB;
        }
        (*(s32 *)((u8 *)arg0 + 0x8C)) = var_r0;
        __asm__ volatile("" ::: "memory");
        if ((s32) ((*(s32 *)((u8 *)temp_r30 + 0x90)) & 0xFFFFFF00) != 0x011F0300) {
            fn_8019C7CC(arg0);
        }
        return;
    }
}
