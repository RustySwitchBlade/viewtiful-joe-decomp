#include "game.h"

s32 fn_800C4C4C(void *);
f32 sinf(f32);

void fn_800CD5D0(void *arg0) {
    f32 temp_f0;
    f32 temp_f13;
    f32 temp_f1;
    f32 var_f13;
    f32 var_f13_2;
    void *temp_r29;
    void *temp_r30;

    temp_r29 = (*(s32 *)((u8 *)arg0 + 0x258));
    temp_r30 = arg0 + 0x114;
    if ((temp_r29 == NULL) || ((s32) ((*(s32 *)((u8 *)temp_r29 + 0x8C)) & 7) != 7) || ((s32) ((*(s32 *)((u8 *)temp_r29 + 0x90)) & 0xFFFF0000) != (s32) ((*(s32 *)((u8 *)temp_r30 + 0x24)) & 0xFFFF0000))) {
        (*(u8 *)((u8 *)arg0 + 0xA4)) = 4U;
        return;
    }
    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x98));
    if ((temp_f13 <= (*(f32 *)((u8 *)temp_r30 + 0x18)))) {
        (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) (temp_f13 + 0.05f);
    }
    var_f13 = (*(f32 *)((u8 *)temp_r30 + 0x20)) + 1.1f;
    (*(f32 *)((u8 *)temp_r30 + 0x20)) = var_f13;
    if ((var_f13 >= 3.1415927f)) {
        do {
            var_f13 -= 6.2831855f;
        } while ((var_f13 >= 3.1415927f));
        (*(f32 *)((u8 *)temp_r30 + 0x20)) = var_f13;
    }
    var_f13_2 = (*(f32 *)((u8 *)temp_r30 + 0x20));
    if ((var_f13_2 <= -3.1415927f)) {
        do {
            temp_f0 = var_f13_2 + 6.2831855f;
            var_f13_2 = temp_f0;
        } while ((temp_f0 <= -3.1415927f));
        (*(f32 *)((u8 *)temp_r30 + 0x20)) = temp_f0;
    }
    temp_f1 = (sinf(*(f32 *)((u8 *)temp_r30 + 0x20)) * 3.0f) + (*(f32 *)((u8 *)temp_r30 + 0x1C));
    (*(f32 *)((u8 *)temp_r30 + 0x1C)) = temp_f1;
    (*(f32 *)((u8 *)arg0 + 0x44)) = (f32) ((*(f32 *)((u8 *)temp_r29 + 0x64)) + (*(f32 *)((u8 *)temp_r30 + 0x4)) + temp_f1);
    (*(f32 *)((u8 *)arg0 + 0x48)) = (f32) ((*(f32 *)((u8 *)temp_r29 + 0x68)) + (*(f32 *)((u8 *)temp_r30 + 0x8)));
    (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x98)) + (*(f32 *)((u8 *)arg0 + 0x9C)));
    (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB4)) * (*(f32 *)((u8 *)arg0 + 0xC4)));
    if ((fn_800C4C4C(arg0) == 2) && ((s32) (*(u8 *)((u8 *)arg0 + 0xA4)) == 2)) {
        (*(f32 *)((u8 *)arg0 + 0xC4)) = (f32) 0.9f;
        (*(s32 *)((u8 *)arg0 + 0x10C)) = 0x01040100;
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) & 0xFFFFDFFF);
        (*(u16 *)((u8 *)arg0 + 0xD4)) = 0;
        (*(f32 *)((u8 *)arg0 + 0x9C)) = (f32) 0.02f;
        (*(u8 *)((u8 *)arg0 + 0xA4)) = 3U;
    }
}
