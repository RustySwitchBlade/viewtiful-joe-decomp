#include "game.h"

void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FBB84[];
extern f32 lbl_801FBBAC[];

void fn_8006A240(void *arg0) {
    f32 *var_r9;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f11;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f8;
    f32 var_f0;
    register u8 temp_r8 asm("r8");
    u8 *sub;

    sub = (u8 *)arg0 + 0x5E8;
    temp_r8 = (*(u8 *)((u8 *)arg0 + 0x91));
    var_r9 = (u8 *)lbl_803381B0 + 0x50000;
    temp_f8 = lbl_803381B0->value52484;
    switch ((s32) temp_r8) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFEFFF);
        var_r9 = lbl_801FBB84;
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x68)) - 4.5f;
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) ((temp_f8 * 1.8f) + (*(f32 *)((u8 *)arg0 + 0x7EC)));
        (*(f32 *)((u8 *)arg0 + 0x68)) = temp_f0;
        if (temp_f0 < 7650.0f) {
            (*(f32 *)((u8 *)arg0 + 0x270)) = (f32) 4.5f;
            { register u8 next asm("r0"); next = temp_r8 + 1; (*(u8 *)((u8 *)arg0 + 0x91)) = next; }
        }
        break;
    case 1:
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7EC));
        if (temp_f13 > 0.0f) {
            var_f0 = (temp_f8 * 1.4f) + temp_f13;
        } else {
            var_f0 = temp_f13 + temp_f8;
        }
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = var_f0;
        __asm__ volatile("" ::: "memory");
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x1000);
        if ((*(f32 *)((u8 *)arg0 + 0x64)) == ((*(f32 *)((u8 *)arg0 + 0x2D4)) + 105.0f)) {
            temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0xA4)) - 0.2f;
            (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0_2;
            if (temp_f0_2 < 0.0f) {
                (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
            }
            temp_f0_3 = (*(f32 *)((u8 *)arg0 + 0x270)) + 0.2f;
            (*(f32 *)((u8 *)arg0 + 0x270)) = temp_f0_3;
            temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0xA4)) + 4.5f;
            if (temp_f0_3 > temp_f13_2) {
                (*(f32 *)((u8 *)arg0 + 0x270)) = temp_f13_2;
            }
        }
        if ((*(f32 *)((u8 *)arg0 + 0x270)) < -6.0f) {
            (*(f32 *)((u8 *)arg0 + 0x270)) = (f32) -6.0f;
        }
        if ((*(f32 *)((u8 *)arg0 + 0x270)) > 6.0f) {
            (*(f32 *)((u8 *)arg0 + 0x270)) = (f32) 6.0f;
        }
        temp_f11 = (*(f32 *)((u8 *)arg0 + 0x270));
        var_r9 = lbl_801FBBAC;
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x68)) - (temp_f11 * temp_f8));
        (*(f32 *)((u8 *)arg0 + 0x6C)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x6C)) + ((temp_f11 * 0.5f * temp_f8 * 3.1415927f) / 180.0f));
        break;
    }
    if (((s16) (*(s16 *)(sub + 0x100)) > 0) || (var_r9 = (f32 *) ((*(s32 *)((u8 *)arg0 + 0x174)) & 0x20), ((var_r9 == NULL) == 0))) {
        fn_800FE8C0(arg0, 3, 0);
    }
}
