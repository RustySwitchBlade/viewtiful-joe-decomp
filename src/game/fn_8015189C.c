#include "game.h"

void fn_800A0094(s32, s32);
void fn_800E348C(s32, s32, s32, s32, s32);
void fn_8010F5F8(s32);
void fn_8018A344(s32, s32);

void fn_8015189C(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    if ((s32) (*(u8 *)(((u8 *)player) + 0x90)) != 0) {
        fn_8018A344(1, 0);
        (*(f32 *)(((u8 *)player) + 0x184)) = (f32) 710.0f;
        (*(f32 *)(((u8 *)player) + 0x188)) = (f32) 1300.0f;
        (*(f32 *)(((u8 *)player) + 0x18C)) = (f32) 2300.0f;
        (*(f32 *)(((u8 *)player) + 0x194)) = (f32) 0.0f;
        (*(u8 *)((u8 *)lbl_803381B0 + 0x52432)) = 1;
        fn_800E348C(((u8 *)player), 0x5B, 0, 1, 9);
        (*(s32 *)(((u8 *)player) + 0x7A8)) = (s32) (((*(s32 *)(((u8 *)player) + 0x7A8)) | 0x20) & 0xFFFFFFFE);
        fn_8010F5F8(((u8 *)player));
        fn_800A0094(0x295, 6);
        (*(s32 *)((u8 *)lbl_803381B0 + 0xA74)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xA74)) | 0x20000000);
        (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
    }
}
