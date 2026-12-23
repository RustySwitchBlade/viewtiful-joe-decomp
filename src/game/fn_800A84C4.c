#include "game.h"

void PSVECAdd(void *, GameVec3 *, void *);
f32 PSVECMag(GameVec3 *);
void PSVECScale(GameVec3 *, GameVec3 *, f32);
void fn_80032FC0(s32, s32, s32);
s32 fn_800AA590(s32, s32);

void fn_800A84C4(void *arg0) {
    GameVec3 sp8;
    register f32 temp_f31 asm("fr31");
    register u8 temp_r11 asm("r11");
    register void *temp_r29 asm("r29");
    register void *temp_r30 asm("r30");
    void *temp_r9;

    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xA4)) + temp_f31);
    switch ((s32) temp_r11) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) (temp_r11 + 1);
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;

    case 1:
        temp_r30 = arg0 + 0x7AC;
        temp_r29 = arg0 + 0x60;
        fn_80032FC0(temp_r30, temp_r29, &sp8);
        fn_800AA590(arg0, 0x2C8);
        if (PSVECMag(&sp8) > (temp_f31 * 30.0f)) {
            fn_800EA3D0(&sp8, &sp8);
            PSVECScale(&sp8, &sp8, (temp_f31 * 30.0f));
            PSVECAdd(temp_r29, &sp8, temp_r29);
            return;
        }
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0x1068));
        (*(s32 *)((u8 *)temp_r9 + 0xA1C)) = (s32) ((*(s32 *)((u8 *)temp_r9 + 0xA1C)) | 0x20);
        { s32 x = *(s32 *)((u8 *)arg0 + 0x7AC); s32 y = *(s32 *)((u8 *)temp_r30 + 0x4); s32 z = *(s32 *)((u8 *)temp_r30 + 0x8);
        *(s32 *)((u8 *)arg0 + 0x60) = x; *(s32 *)((u8 *)temp_r29 + 0x4) = y; *(s32 *)((u8 *)temp_r29 + 0x8) = z; }
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        return;
    case 2:
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x830)) != 0xFF) {
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFCF);
        }
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x9000);
        return;
    }
}
