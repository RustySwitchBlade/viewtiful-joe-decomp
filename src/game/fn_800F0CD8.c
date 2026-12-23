#include "game.h"

extern f32 lbl_80202744[];
extern f32 lbl_80202748[];
extern u8 lbl_802C6A14[];

void fn_800F0CD8(void *arg0) {
    GameSub *temp_r8;

    temp_r8 = lbl_803381B0->sub;
    (*(u8 *)((u8 *)arg0 + 0x794)) = (u8) lbl_802C6A14[0];
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((*(f32 *)((u8 *)temp_r8 + 0x68)) + lbl_80202744[0]);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((*(f32 *)((u8 *)temp_r8 + 0x68)) - lbl_80202748[0]);
    }
}
