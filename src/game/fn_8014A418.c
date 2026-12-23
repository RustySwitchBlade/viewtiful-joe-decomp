#include "game.h"

void fn_800F49B4(s32);
void fn_800F93A4(s32, s32, s32, s32, s32);
extern f64 lbl_80208378[];
extern f32 lbl_80208380[];

void fn_8014A418(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0xCD));
    switch ((s32) temp_r0) {
    case 0:
        fn_800F93A4(((u8 *)player), 2, 0, 1, 5);
        (*(u8 *)((u8 *)arg0 + 0xCD)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xCD)) + 1);
        return;
    case 2:
        player->position184.z = (f32) ((f64) player->position184.z + lbl_80208378[0]);
        fn_800F49B4(0x1F);
        if (player->position184.z > lbl_80208380[0]) {
            (*(u8 *)((u8 *)arg0 + 0xCD)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xCD)) + 1);
            (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
        }

    case 1:
        return;
    }
}
