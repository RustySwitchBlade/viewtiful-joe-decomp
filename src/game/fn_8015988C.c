#include "game.h"

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
extern f32 lbl_80209984[];
extern f32 lbl_80209988[];
extern f32 lbl_8020998C[];
extern f32 lbl_80209990[];
extern f32 lbl_80209994[];
extern f32 lbl_80209998[];
extern f32 lbl_8020999C[];

void fn_8015988C(void *arg0) {
    GameRecord2C *temp_r30;

    temp_r30 = lbl_803381B0->records18;
    fn_80004FF8(lbl_80209984[0], lbl_80209988[0], lbl_8020998C[0], lbl_80209990[0], lbl_80209994[0], lbl_80209998[0]);
    temp_r30->value18 = lbl_8020999C[0];
}
