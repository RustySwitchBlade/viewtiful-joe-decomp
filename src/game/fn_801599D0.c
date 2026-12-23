#include "game.h"

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
extern f32 lbl_802099D8[];
extern f32 lbl_802099DC[];
extern f32 lbl_802099E0[];
extern f32 lbl_802099E4[];
extern f32 lbl_802099E8[];
extern f32 lbl_802099EC[];
extern f32 lbl_802099F0[];

void fn_801599D0(void *arg0) {
    GameRecord2C *temp_r30;

    temp_r30 = lbl_803381B0->records18;
    fn_80004FF8(lbl_802099D8[0], lbl_802099DC[0], lbl_802099E0[0], lbl_802099E4[0], lbl_802099E8[0], lbl_802099EC[0]);
    temp_r30->value18 = lbl_802099F0[0];
}
