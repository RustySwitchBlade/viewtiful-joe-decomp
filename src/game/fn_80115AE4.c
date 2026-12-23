#include "game.h"

s32 fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void *fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_8012A0E4(s32, s32);
void fn_801894D8(s32);
extern f32 lbl_80204508[];
extern f32 lbl_8020450C[];
extern f32 lbl_80204510[];
extern f32 lbl_80204514[];
extern f32 lbl_80204518[];
extern f32 lbl_8020451C[];
extern f32 lbl_80204520[];
extern f32 lbl_80204524[];
extern f32 lbl_80204528[];
extern f32 lbl_8020452C[];
extern f32 lbl_80204530[];
extern f32 lbl_80204534[];
extern f32 lbl_80204538[];

void fn_80115AE4(void) {
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r9;
    void *temp_r9_2;

    temp_r3 = fn_800F47C8(-1, 0x40000007, 0x35, 0, 0xFF, 0x202, 0, lbl_80204508[0], lbl_8020450C[0], lbl_80204510[0], lbl_80204514[0]);
    if (temp_r3 != NULL) {
        *(GameVec3 *)((u8 *)temp_r3 + 0x7AC) = *(GameVec3 *)((u8 *)temp_r3 + 0x60);
    }
    temp_r3_2 = fn_800F47C8(-1, 0x40000007, 0x34, 0, 0xFF, 0x202, 0, lbl_80204508[0], lbl_80204518[0], lbl_80204510[0], lbl_80204514[0]);
    if (temp_r3_2 != NULL) {
        *(GameVec3 *)((u8 *)temp_r3_2 + 0x7AC) = *(GameVec3 *)((u8 *)temp_r3_2 + 0x60);
    }
    fn_800F47C8(-1, 0x40000007, 0x3B, 0, 0xFF, 0x202, 0, lbl_80204508[0], lbl_8020451C[0], lbl_80204520[0], lbl_80204524[0]);
    fn_800F47C8(-1, 0x40000007, 0x3C, 0, 0xFF, 0x202, 0, lbl_80204508[0], lbl_80204528[0], lbl_8020452C[0], lbl_80204530[0]);
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x124)) & 0x04000000) {
        fn_8009F3C4(-1, 0x6B707, 3, 0, 0xFF, lbl_80204508[0], lbl_80204508[0], lbl_80204534[0], lbl_80204538[0], 0x300201, 0xFF, 0);
        (*(s32 *)((u8 *)lbl_803381B0 + 0xC5C)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xC5C)) | 0x80000000);
        fn_801894D8(1);
        fn_8012A0E4(0, 3);
        return;
    }
    fn_8012A0E4(0, 4);
}
