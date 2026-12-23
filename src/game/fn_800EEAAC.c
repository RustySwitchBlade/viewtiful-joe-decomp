#include "game.h"

s32 fn_80005378(s32, s32, f32);
void fn_800FE8C0(s32, s32, s32);
void fn_80129D10(s32, s32);

void fn_800EEAAC(void *arg0) {
    f32 temp_f0;
    s32 *temp_r9;
    s32 *temp_r9_2;
    u8 temp_r0;
    void *temp_r30;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_r30 = (*(s32 *)((u8 *)arg0 + 0x808));
    switch ((s32) temp_r0) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x804)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x804)) | 0x80000000);
        fn_80005378(2, 0xF, 10.0f);
        fn_80129D10(1, 0x1B);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        return;
    case 1:
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x74)) + 0.017453292f;
        (*(f32 *)((u8 *)arg0 + 0x74)) = temp_f0;
        if (temp_f0 > 1.134464f) {
            fn_80005378(2, 0x14, 10.0f);
            temp_r9 = (*(s32 *)((u8 *)arg0 + 0x304));
            *temp_r9 &= 0xFBFFFFFF;
            if (temp_r30 != NULL) {
                temp_r9_2 = (*(s32 *)((u8 *)temp_r30 + 0x304));
                *temp_r9_2 |= 0x04000000;
            }
            fn_800FE8C0(arg0, 1, 0);
            fn_80129D10(1, 0x1C);
        }
        return;
    }
}
