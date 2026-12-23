#include "types.h"

extern u32 lbl_80316B04;
extern volatile u32 lbl_80316B08;
extern volatile u32 lbl_80316B0C;
void fn_801B3310(void);
void fn_801B2E1C(void);
void fn_801B2E6C(u32 data, u32 length);

/* Writes 0x1000 to the register at 0xCC003000 and calls fn_801B3310. Then
   passes the value lbl_80316B04 had on entry to fn_801B2E6C, with 0x400 while
   lbl_80316B08 is not zero (taking one off it and advancing lbl_80316B04) and
   otherwise with lbl_80316B0C, which it clears. */
void fn_801B336C(void) {
    u32 data = lbl_80316B04;
    u32 length;

    *(volatile u32 *)0xCC003000 = 0x1000;
    fn_801B3310();
    if (lbl_80316B08 != 0) {
        length = 0x400;
        lbl_80316B04 += 0x400;
        lbl_80316B08--;
    } else {
        length = lbl_80316B0C;
        lbl_80316B0C = 0;
    }
    fn_801B2E1C();
    fn_801B2E6C(data, length);
}
