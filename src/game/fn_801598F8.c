#include "game.h"

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
extern f32 lbl_802099A0[];
extern f32 lbl_802099A4[];
extern f32 lbl_802099A8[];
extern f32 lbl_802099AC[];
extern f32 lbl_802099B0[];
extern f32 lbl_802099B4[];
extern f32 lbl_802099B8[];

void fn_801598F8(void *arg0) {
    GameRecord2C *temp_r30;

    temp_r30 = lbl_803381B0->records18;
    fn_80004FF8(lbl_802099A0[0], lbl_802099A4[0], lbl_802099A8[0], lbl_802099AC[0], lbl_802099B0[0], lbl_802099B4[0]);
    temp_r30->value18 = lbl_802099B8[0];
}
