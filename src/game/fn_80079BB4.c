#include "game.h"

void *fn_800C513C(s32, s32, s32);
void fn_800C52FC(s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern f32 lbl_801FCCDC[];
extern f32 lbl_801FCCE0[];
extern f32 lbl_801FCCE4[];
extern f32 lbl_801FCCE8[];

void fn_80079BB4(s32 arg0, s32 arg1, f32 farg0) {
    void *temp_r3;

    temp_r3 = fn_800C513C(0x128, 0, arg1);
    if (temp_r3 != NULL) {
        fn_800C52FC(temp_r3, 0x8000, 0xF0, 3, 2, lbl_801FCCDC[0], farg0, lbl_801FCCE0[0], lbl_801FCCE4[0]);
        (*(f32 *)((u8 *)temp_r3 + 0x58)) = (f32) lbl_801FCCE8[0];
    }
}
