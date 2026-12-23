#include "game.h"


void fn_800C93D0(void *arg0) {
    f32 var_f13;
    void *temp_r7;
    void *temp_r8;

    temp_r7 = arg0 + 0x114;
    if ((s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xC8C)) & 0xFFFF0000) == 0x02000000) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 0x1000);
    }
    temp_r8 = (*(s32 *)((u8 *)arg0 + 0x258));
    (*(f32 *)((u8 *)temp_r7 + 0x8)) = (f32) (*(f32 *)((u8 *)temp_r8 + 0x2DC));
    (*(f32 *)((u8 *)arg0 + 0x40)) = (f32) (*(f32 *)((u8 *)(*(s32 *)((u8 *)temp_r8 + 0x84)) + 0xA0));
    (*(f32 *)((u8 *)arg0 + 0x44)) = (f32) ((*(f32 *)((u8 *)temp_r7 + 0x8)) + 5.0f);
    (*(f32 *)((u8 *)arg0 + 0x48)) = (f32) (*(f32 *)((u8 *)(*(s32 *)((u8 *)temp_r8 + 0x84)) + 0xA8));
    var_f13 = (400.0f - ((*(f32 *)((u8 *)temp_r8 + 0x64)) - (*(f32 *)((u8 *)temp_r7 + 0x8)))) / 400.0f;
    if (var_f13 < 0.0f) {
        var_f13 = 0.0f;
    }
    if (var_f13 > 1.0f) {
        var_f13 = 1.0f;
    }
    (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((var_f13 * 64.0f) + 64.0f);
}
