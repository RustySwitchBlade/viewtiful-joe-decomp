#include "game.h"

void fn_800091D4(void);
int OSGetResetButtonState(void);
extern u32 lbl_8026EC34[];
extern u8 lbl_803381B9;

void fn_800E1B1C(void) {
    u32* flags = &lbl_803381B4;
    fn_800091D4();
    if ((lbl_803381B4 & 0x40000000) && OSGetResetButtonState() == 0) {
        *flags = (*flags & 0xBFFFFFFF) | 0x80000000;
        lbl_803381B0->flagsA80 |= 0x1000;
    }
    if (lbl_803381B4 & 0x80000000) {
        *flags = (lbl_803381B4 & 0x7FFFFFFF) | 0x18000200;
    } else {
        if (OSGetResetButtonState() == 1) {
            *flags |= 0x40000000;
        }
        if ((lbl_8026EC34[0] & 0x1600) == 0x1600) {
            if (lbl_803381B9++ > 30) {
                lbl_803381B9 = 0;
                *flags |= 0x18000200;
            } else {
                *flags &= 0xEFFFFFFF;
            }
        } else {
            lbl_803381B9 = 0;
        }
    }
}
