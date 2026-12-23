#include "game.h"

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800F93A4(s32, s32, s32, s32, s32);
extern f32 lbl_80206C70[];
extern f32 lbl_80206C74[];
extern f32 lbl_80206C78[];
extern f32 lbl_80206C7C[];
extern f32 lbl_80206C80[];
extern f32 lbl_80206C84[];
extern f32 lbl_80206C88[];
extern f32 lbl_80206C8C[];

void fn_80134E14(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0xCE));
    switch ((s32) temp_r0) {
    case 0:
        fn_800F93A4(player, 2, 0, 1, 5);
        fn_800E28FC(0x04000000, 0, 0xFF, 0x2D, 0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_80206C70[0], lbl_80206C74[0], lbl_80206C78[0], lbl_80206C7C[0], lbl_80206C80[0], lbl_80206C84[0]);
        (*(u8 *)((u8 *)arg0 + 0xCE)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xCE)) + 1);
        return;
    case 1:
        temp_f0 = player->position184.z + lbl_80206C88[0];
        player->position184.z = temp_f0;
        if (temp_f0 > lbl_80206C8C[0]) {
            (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
            (*(u8 *)((u8 *)arg0 + 0xCE)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xCE)) + 1);
        }
        return;
    }
}
