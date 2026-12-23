#include "types.h"

/* volatile: the original reads lbl_803381A8 and lbl_803381A4 back after storing them. */
extern volatile s32 lbl_803381A0;
extern volatile s32 lbl_803381A4;
extern volatile s32 lbl_803381A8;
extern volatile u8 lbl_803381AC;

void fn_800E0C1C(void) {
    lbl_803381A0 = lbl_803381A4 = lbl_803381A8 = -1;
    lbl_803381AC = 0;
}
