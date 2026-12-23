#include "game.h"

void fn_8000BE1C(int a);
void fn_80129984(void);

void fn_800E1384(void) {
    u32 value = lbl_803381B0->unk594;

    if (value == 0) {
        fn_8000BE1C(4);
        lbl_803381B0->unkA48 = value;
        lbl_803381B0->unk594 = (u32)lbl_803381B0->unk580;
        lbl_803381B0->unk598 = lbl_803381B0->unk584;
        lbl_803381B0->unkA4C = value;
        fn_80129984();
    }
}
