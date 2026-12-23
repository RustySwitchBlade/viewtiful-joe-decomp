#include "game.h"

s32 fn_800A0780(s32, s32);
void fn_800A1198(s32);
void fn_800A3B84(s32);
void *fn_800C513C(s32, s32, s32);
void fn_800E2BD4(f32, f32, f32, s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);
extern f32 lbl_8020010C[];

void fn_800BD4C0(void *arg0) {
    void *temp_r10;
    void *temp_r3;

    if (fn_800A0780(arg0, (*(u8 *)((u8 *)arg0 + 0x95))) != 0) {
        fn_800E2BD4((*(f32 *)((u8 *)arg0 + 0x60)), (*(f32 *)((u8 *)arg0 + 0x64)), (*(f32 *)((u8 *)arg0 + 0x68)), (*(s16 *)((u8 *)(*(s32 *)((u8 *)lbl_803381B0 + 0x20)) + 0x3A8)), (*(u8 *)((u8 *)arg0 + 0x794)), 0, 1);
        temp_r10 = (*(s32 *)((u8 *)lbl_803381B0 + 0x20));
        (*(s16 *)((u8 *)temp_r10 + 0x3A8)) = (u16) ((*(s16 *)((u8 *)temp_r10 + 0x3A8)) + 1);
    }
    fn_80129D10(0, 0x6F);
    temp_r3 = fn_800C513C(0x126, 1, arg0 + 0x19C);
    if (temp_r3 != NULL) {
        (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) lbl_8020010C[0];
        (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 0x2000);
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
    fn_800A3B84(arg0);
    fn_800A1198(arg0);
}
