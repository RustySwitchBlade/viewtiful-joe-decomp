#include "game.h"

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
extern f32 lbl_802099BC[];
extern f32 lbl_802099C0[];
extern f32 lbl_802099C4[];
extern f32 lbl_802099C8[];
extern f32 lbl_802099CC[];
extern f32 lbl_802099D0[];
extern f32 lbl_802099D4[];

void fn_80159964(void *arg0) {
    GameRecord2C *temp_r30;

    temp_r30 = lbl_803381B0->records18;
    fn_80004FF8(lbl_802099BC[0], lbl_802099C0[0], lbl_802099C4[0], lbl_802099C8[0], lbl_802099CC[0], lbl_802099D0[0]);
    temp_r30->value18 = lbl_802099D4[0];
}
