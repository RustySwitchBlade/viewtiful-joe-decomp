#include "game.h"

void fn_8019C7CC(s32);
void fn_8019CD98(s32);

void fn_800EF42C(void *arg0) {
    lbl_803381B0->flagsA8C &= 0x7FFFFFFF;
    fn_8019C7CC(arg0);
    lbl_803381B0->flagsA98 |= 0x800;
    { s32 temp_value = (*(s32 *)((u8 *)arg0 + 0x780)); if (temp_value != 0) {
        fn_8019CD98(temp_value);
    } }
}
