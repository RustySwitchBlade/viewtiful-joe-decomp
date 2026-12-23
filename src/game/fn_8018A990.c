#include "game.h"

void fn_800037C8(void);
void fn_80003B90(void);
void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
void fn_80003FEC(void);
void fn_80005108(s32, s32);

/* Does nothing for mode 2. The other modes run the same calls and differ in fn_800050EC, which only modes 0 and 1 call. */
void fn_8018A990(s32 mode) {
    if (mode == 2) {
        return;
    }
    lbl_803381B0->flagsA70 &= ~0x40;
    lbl_803381B0->flagsA78 &= ~0x1A400000;
    lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 1.0f;
    fn_800037C8();
    fn_80003B90();
    lbl_803381B0->flagsA78 |= 0x10000;
    fn_80003480();
    if (mode == 0) {
        fn_800050EC(0, 2, 0);
    } else if (mode == 1) {
        fn_800050EC(0, 2, 1);
    }
    fn_80003FEC();
    fn_80005108(0, 1);
    lbl_803381B0->flagsA78 &= ~0x10000;
}
