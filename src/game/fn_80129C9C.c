#include "game.h"

void fn_8011FD58(s32, s32);
extern f32 lbl_802064DC[];
extern f32 lbl_802064E0[];
extern f32 lbl_802064E4[];
extern f32 lbl_802064E8[];
extern f32 lbl_802064EC[];
extern u8 lbl_802D9D0C[];

void fn_80129C9C(void) {
    u8 *base = lbl_802D9D0C;
    (*(u8 *)(base + 0x328)) = 0;
    (*(f32 *)(base + 0x33C)) = (f32) lbl_802064DC[0];
    (*(f32 *)(base + 0x334)) = (f32) lbl_802064E0[0];
    (*(f32 *)(base + 0x32C)) = (f32) lbl_802064E4[0];
    (*(f32 *)(base + 0x338)) = (f32) lbl_802064E8[0];
    (*(f32 *)(base + 0x330)) = (f32) lbl_802064EC[0];
    fn_8011FD58(1, 2);
}
