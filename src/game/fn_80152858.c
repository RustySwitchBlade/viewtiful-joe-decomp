#include "game.h"

void fn_8009F65C(s32);
s32 fn_8009F7C4(s32);
void *fn_8009F844(s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
void fn_800F93A4(s32, s32, s32, s32, s32);
void fn_8010F5F8(s32);
void fn_8018A344(s32, s32);

void fn_80152858(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    void *temp_r31;

    temp_r31 = fn_8009F844(0xBE);
    if (fn_8009F7C4(0xBE) != 0) {
        fn_8018A344(1, 3);
        fn_8009FEC0(0xBE, 3, 6);
        fn_8009FEC0(8, 4, 6);
        fn_800F93A4(((u8 *)player), 0x5B, 0, 0, 0);
        fn_800A0094(0x295, 6);
        fn_8009F65C(1);
        player->flags7A8 |= 0x21;
        player->position184.x = 0.0f;
        lbl_803381B0->flagsA78 &= 0xFFEFFFFF;
        (*(f32 *)(((u8 *)player) + 0x198)) = (f32) 0.0f;
        (*(f32 *)(((u8 *)player) + 0x190)) = (f32) 0.0f;
        (*(f32 *)(((u8 *)player) + 0x194)) = (f32) 0.0f;
        fn_8010F5F8(((u8 *)player));
        if (temp_r31 != NULL) {
            (*(f32 *)((u8 *)temp_r31 + 0x194)) = (f32) 3.1415927f;
            (*(f32 *)((u8 *)temp_r31 + 0x188)) = (f32) 1000.0f;
            (*(s32 *)((u8 *)temp_r31 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r31 + 0x8C)) | 0x800000);
            (*(f32 *)((u8 *)temp_r31 + 0x64)) = (f32) 1000.0f;
            (*(f32 *)((u8 *)temp_r31 + 0x1B8)) = (f32) 1000.0f;
            (*(f32 *)((u8 *)temp_r31 + 0x2EC)) = (f32) 3.1415927f;
            (*(f32 *)((u8 *)temp_r31 + 0x260)) = (f32) 1000.0f;
        }
        (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
    }
}
