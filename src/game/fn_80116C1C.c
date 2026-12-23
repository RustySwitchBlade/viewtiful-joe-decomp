#include "game.h"

void *fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_8012A0E4(s32, s32);
extern f32 lbl_8020476C[];
extern f32 lbl_80204770[];
extern f32 lbl_80204774[];
extern f32 lbl_80204778[];
extern f32 lbl_8020477C[];

void fn_80116C1C(void) {
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r9;
    void *temp_r9_2;

    temp_r3 = fn_800F47C8(-1, 7, 0x35, 0, 0xFF, 0x202, 0, lbl_8020476C[0], lbl_80204770[0], lbl_80204774[0], lbl_80204778[0]);
    if (temp_r3 != NULL) {
        *(GameVec3 *)((u8 *)temp_r3 + 0x7AC) = *(GameVec3 *)((u8 *)temp_r3 + 0x60);
    }
    temp_r3_2 = fn_800F47C8(-1, 7, 0x34, 0, 0xFF, 0x202, 0, lbl_8020476C[0], lbl_8020477C[0], lbl_80204774[0], lbl_80204778[0]);
    if (temp_r3_2 != NULL) {
        *(GameVec3 *)((u8 *)temp_r3_2 + 0x7AC) = *(GameVec3 *)((u8 *)temp_r3_2 + 0x60);
    }
    fn_8012A0E4(0, 0);
}
