#include "types.h"

extern volatile u32 lbl_80316B10;
extern volatile u32 lbl_80316B08;
extern volatile u32 lbl_80316B0C;
extern volatile u32 lbl_8024AFD0;

/* Takes up to 0x1FC00 off lbl_80316B10, stores that amount divided by 0x400 in
   lbl_80316B08 and the remainder in lbl_80316B0C, and sets lbl_8024AFD0 to 2. */
void fn_801B3310(void) {
    u32 size;

    if (lbl_80316B10 > 0x1FC00) {
        size = 0x1FC00;
    } else {
        size = lbl_80316B10;
    }
    lbl_80316B10 -= size;
    lbl_8024AFD0 = 2;
    lbl_80316B08 = size >> 10;
    lbl_80316B0C = size & 0x3FF;
}
